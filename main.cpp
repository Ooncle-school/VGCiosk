#include <chrono>
#include <thread>
#include "lvgl/lvgl.h"
#include "debug.hpp"

#ifdef FORLINUX

    #include <fcntl.h>
    #include <sys/ioctl.h>
    #include <linux/kd.h>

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

        //make it so you cant type in the terminal by setting graphics mode in tty1
        int tty_fd = open("/dev/tty1", O_RDWR);
        ioctl(tty_fd, KDSETMODE, KD_GRAPHICS);

        //create the display object and set it at the framebuffer
        lv_display_t *disp = lv_linux_fbdev_create();
        #ifdef DEBUG
            if(disp == nullptr){debug("disp is null"); return 1;};
        #endif
        
        lv_linux_fbdev_set_file(disp, "/dev/fb0");
        

        //create touchscreen and set it at the event input
        lv_indev_t *touch = lv_evdev_create(LV_INDEV_TYPE_POINTER, "/dev/input/event0");
        #ifdef DEBUG
            if(touch == nullptr){debug("touch is null"); return 1;};
        #endif

        lv_indev_set_display(touch, disp);

        #ifdef MOUSE
            //create the mouse and set it at the event input
            lv_indev_t *mouse = lv_evdev_create(LV_INDEV_TYPE_POINTER, "/dev/input/event1");
                #ifdef DEBUG
                    if(mouse == nullptr){debug("mouse is null"); return 1;};
                #endif

                lv_indev_set_display(mouse, disp);

                //create the mouse object
                //lv_layer_sys makes it on top of all the elements
                lv_obj_t *cursor_obj = lv_image_create(lv_layer_sys());
                lv_image_set_src(cursor_obj, LV_SYMBOL_UP);
                lv_indev_set_cursor(mouse, cursor_obj);
        #endif
    #endif
    
    //EVERYTHING AFTER THIS IS A PLACEHOLDER
    //TODO: MAKE THE ACTUAL UI
    //get the active screen
    lv_obj_t *activeScreen = lv_screen_active(); 
    lv_obj_t *title = lv_label_create(activeScreen);
    lv_label_set_text(title, "Hello, World");
    lv_obj_center(title);

    while (true) {
        uint32_t time_till_next = lv_timer_handler();
        std::this_thread::sleep_for(std::chrono::milliseconds(time_till_next));
    }
}
