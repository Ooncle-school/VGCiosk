#include <chrono>
#include <thread>
#include "lvgl/lvgl.h"
#include "debug.hpp"

#ifdef FORLINUX

    #include <fcntl.h>
    #include <sys/ioctl.h>
    #include <linux/kd.h>
    #include <linux/vt.h>
    #include <termios.h>
    #include <unistd.h>


    //called by lv_tick_set_cb to advance the clock.
    //On LV_USE_SDL it defaults something, so this is only used on linux
    static uint32_t tick(){
        static auto start = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::milliseconds>(now - start).count();
    }
#endif


int main(){
    //initialize lvgl
    lv_init();

    #ifndef FORLINUX
        //create a small preview window
        lv_display_t * disp = lv_sdl_window_create(800, 480);
        #ifdef DEBUG
            if(disp == nullptr){debug("disp is null"); return 1;};
        #endif

        //create the mouse
        lv_indev_t * mouse = lv_sdl_mouse_create();
        #ifdef DEBUG
            if(mouse == nullptr){debug("disp is null"); return 1;};
        #endif

    #else
        //set tick as the clock lvgl uses
        lv_tick_set_cb(tick);

        //make it so you cant type in the terminal using termios
        const char *tty_path = ttyname(STDIN_FILENO);
        int tty_fd = (tty_path != nullptr) ? open(tty_path, O_RDWR) : -1;
        #ifdef DEBUG
            if(tty_fd <= -1){debug("tty_fd is 0"); return 1;};
        #endif

        //create a tty descriptor struct and fill with current attributes
        struct termios tty;
        tcgetattr(tty_fd, &tty);

        //set echo and icanon to 0 
        tty.c_lflag &= ~(ECHO | ICANON); 

        //apply new attributes
        tcsetattr(tty_fd, TCSANOW, &tty);

        //hide the cursor
        write(tty_fd, "\033[?25l", 6);
    
        //get the current active vtt
        struct vt_stat vts;
        int result = ioctl(tty_fd, VT_GETSTATE, &vts);
        #ifdef DEBUG 
            if(result != 0){debug("ioctl failed"); return 1;};
        #endif

        uint16_t app_vt = vts.v_active;

        //create the display object and set it at the framebuffer
        lv_display_t *disp = lv_linux_fbdev_create();
        #ifdef DEBUG
            if(disp == nullptr){debug("disp is null"); return 1;};
        #endif
        
        lv_linux_fbdev_set_file(disp, "/dev/fb0");

        //set the mouse to nullptr so if there is no mouse the function still works
        lv_obj_t *cursor_obj = nullptr;

        #ifdef MOUSE
            //create the mouse object
            //lv_layer_sys makes it on top of all the elements
            cursor_obj = lv_image_create(lv_layer_sys());
            lv_image_set_src(cursor_obj, LV_SYMBOL_UP);
        #endif

        //bind inputs automatically
        //should detect a touchscreen (and other inputs) if one exists
        lv_result_t res = lv_evdev_discovery_start([](lv_indev_t *indev, lv_evdev_type_t type, void *user_data){
            #ifdef MOUSE
                if(type == LV_EVDEV_TYPE_REL){


                    lv_display_t *disp = lv_linux_fbdev_create();
                    #ifdef DEBUG
                        if(disp == nullptr){debug("disp is null"); return 1;};
                    #endif

                    //get width and height
                    int32_t w = lv_display_get_horizontal_resolution(disp);
                    int32_t h = lv_display_get_vertical_resolution(disp);

                    //clamp mouse to screen
                    lv_evdev_set_calibration(indev, 0, 0, w - 1, h - 1);

                    lv_indev_set_cursor(indev, (lv_obj_t *)user_data);
                }
            #endif
        }, cursor_obj);

        #ifdef DEBUG
            if (res != LV_RESULT_OK){ debug("evdev discovery failed"); return 1;};
        #endif
    #endif
    
    //EVERYTHING AFTER THIS IS A PLACEHOLDER
    //TODO: MAKE THE ACTUAL UI
    
    //get the active screen
    lv_obj_t *activeScreen = lv_screen_active(); 
    lv_obj_t *title = lv_label_create(activeScreen);
    lv_label_set_text(title, "Hello, World");
    lv_obj_center(title);

    //we need this in the loop
    #ifdef FORLINUX
        static bool wasActive;
    #endif

    while (true) {
        bool isActive = true;
        #ifdef FORLINUX
            //check if the current tty is active
            result = ioctl(tty_fd, VT_GETSTATE, &vts);
            #ifdef DEBUG
                if(result != 0){debug("ioctl failed in main loop"); return 1;};
            #endif

            //check if the current screen
            isActive = (vts.v_active == app_vt);

            //if the current screen is active and was not active redraw it so it appears
            if(isActive && !wasActive){
                lv_obj_invalidate(lv_screen_active());
                #ifdef MOUSE
                    lv_obj_invalidate(lv_layer_sys());
                #endif
                }
            wasActive = isActive;
        #endif

        //pass it lvgl time handler every frame so it can see the time
        if(isActive){
        uint32_t time_till_next = lv_timer_handler();
        std::this_thread::sleep_for(std::chrono::milliseconds(time_till_next));
        }
    }
}
