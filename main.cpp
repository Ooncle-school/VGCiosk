#include <chrono>
#include <thread>
#include "lvgl/lvgl.h"
#include "debug.hpp"
#include "IBMPlexSans-Medium.h"
#include "theme.hpp"

#ifdef FORLINUX

    #include <fcntl.h>
    #include <sys/ioctl.h>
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

void initScreen(lv_obj_t *activeScreen){
    lv_obj_set_style_bg_color(activeScreen, lv_color_hex(THEME_SCREEN_COLOR), 0);
    lv_obj_set_flex_flow(activeScreen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(activeScreen, 0, 0);
    lv_obj_set_style_pad_row(activeScreen, 0, 0);
}

//fonts
lv_font_t *fontSmall;
lv_font_t *fontMid;
lv_font_t *fontLarge;

//styles
static lv_style_t buttonTopBar;

//home screen
static lv_obj_t *homeScreen;

//the tabs at the top of the navbar
static constexpr int TABCOUNT = 3;
static constexpr const char *TABNAMES[TABCOUNT] = {"page 1", "page 2",  "page 3"};
static lv_obj_t *navButtons[TABCOUNT];
static lv_obj_t *pages[TABCOUNT];

void createNav(lv_obj_t *activeScreen){

    //create the top bar
    lv_obj_t * topBar = lv_obj_create(activeScreen);
    lv_obj_set_size(topBar, lv_pct(100), THEME_TOP_HEIGHT);
    lv_obj_set_style_pad_column(topBar, THEME_TOP_PAD_HORIZONTAL, 0);
    lv_obj_set_style_pad_row(topBar, THEME_TOP_PAD_VERTICAL, 0);
    lv_obj_set_flex_flow(topBar, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_bg_color(topBar, lv_color_hex(THEME_TOP_COLOR), 0);
    lv_obj_set_flex_align(topBar, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_left(topBar, THEME_TOP_PAD_HORIZONTAL, 0);
    lv_obj_set_style_border_side(topBar, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(topBar, THEME_TOP_BORDER_WIDTH, 0);
    lv_obj_set_style_border_color(topBar, lv_color_hex(THEME_TOP_BORDER_COLOR), 0);

    //create the x button
    lv_obj_t *xButton = lv_button_create(topBar);
    lv_obj_set_hidden(xButton, true);
    lv_obj_set_height(xButton, THEME_TOP_X_HEIGHT);
    lv_obj_set_style_bg_opa(xButton, 0, 0);

    //update layout so that get height doesnt fail
    lv_obj_update_layout(topBar);
    int height =  lv_obj_get_height(xButton);
    lv_obj_set_width(xButton, height);

    //add the x symbol
    int32_t pad = THEME_TOP_X_PAD_AMOUNT;
    int32_t end = height-pad;

    //create the lines
    static lv_point_precise_t line1[] = { {0, 0}, {0, 0} };
    static lv_point_precise_t line2[] = { {0, 0}, {0, 0} };

    line1[0] = {(lv_value_precise_t)pad, (lv_value_precise_t)pad};
    line1[1] = {(lv_value_precise_t)end, (lv_value_precise_t)end};

    line2[0] = {(lv_value_precise_t)end, (lv_value_precise_t)pad};
    line2[1] = {(lv_value_precise_t)pad, (lv_value_precise_t)end};

    lv_obj_t *line1Obj = lv_line_create(xButton);
    lv_line_set_points(line1Obj, line1, 2);
    lv_obj_set_style_line_width(line1Obj, THEME_TOP_X_LINE_WIDTH, 0);
    lv_obj_set_style_line_color(line1Obj, lv_color_hex(THEME_TOP_X_COLOR), 0);
    lv_obj_set_style_line_rounded(line1Obj, true, 0);
    lv_obj_set_clickable(line1Obj, false);

    lv_obj_t *line2Obj = lv_line_create(xButton);
    lv_line_set_points(line2Obj, line2, 2);
    lv_obj_set_style_line_width(line2Obj, THEME_TOP_X_LINE_WIDTH, 0);
    lv_obj_set_style_line_color(line2Obj, lv_color_hex(THEME_TOP_X_COLOR), 0);
    lv_obj_set_style_line_rounded(line2Obj, true, 0);
    lv_obj_set_clickable(line2Obj, false);

    //align xButton to top right
    lv_obj_set_ignore_layout(xButton, true);
    lv_obj_align(xButton, LV_ALIGN_RIGHT_MID, 0, 0);

    //callback
    lv_obj_add_event_cb(xButton, [](lv_event_t *event){

        lv_obj_t *xButton = lv_event_get_target_obj(event);
        lv_obj_t **navButtons = (lv_obj_t **)lv_event_get_user_data(event);

        //reset the state
        for(uint32_t i = 0; i < TABCOUNT; i++){
            if(lv_obj_has_state(navButtons[i], LV_STATE_CHECKED)){
                lv_obj_remove_state(navButtons[i], LV_STATE_CHECKED);
                lv_obj_set_hidden(pages[i], true);
            }
        }

        //set to homescreen
        lv_obj_set_hidden(homeScreen, false);
        lv_obj_set_hidden(xButton, true);

    }, LV_EVENT_CLICKED, navButtons);

    //create the buttons
    for(int i = 0; i < TABCOUNT; i++){
        navButtons[i] = lv_button_create(topBar);

        //hand the index over to the cb function
        lv_obj_add_event_cb(navButtons[i], [](lv_event_t *event){

            lv_obj_t *xButton = (lv_obj_t *)lv_event_get_user_data(event);

            // Subtract 1 because xButton is child index 0 in topBar
            lv_obj_t *clickedBtn = lv_event_get_target_obj(event);
            uint32_t index = lv_obj_get_index(clickedBtn) - 1;

            //if the homescreen isnt hidden hide it
            if(!lv_obj_is_hidden(homeScreen)){ 
                lv_obj_set_hidden(homeScreen, true);
                lv_obj_set_hidden(xButton, false);
            }
            
            //set the state
            for(uint32_t j = 0; j < TABCOUNT; j++){
                if(j == index){
                    lv_obj_add_state(navButtons[j], LV_STATE_CHECKED);
                    lv_obj_set_hidden(pages[j], false);
                }else{
                    lv_obj_remove_state(navButtons[j], LV_STATE_CHECKED);
                    lv_obj_set_hidden(pages[j], true);
                }
            }
        }, LV_EVENT_CLICKED, xButton);

        //set the style
        lv_obj_add_style(navButtons[i], &buttonTopBar, 0);
        lv_obj_set_style_bg_color(navButtons[i], lv_color_hex(THEME_TOP_BUTTON_SELECTED_COLOR), LV_STATE_CHECKED);

        //TODO: move to the style
        #ifdef THEME_TOP_BUTTON_SELECTED_SHADOW
            lv_obj_set_style_shadow_width(navButtons[i], THEME_TOP_BUTTON_SELECTED_SHADOW_WIDTH, LV_STATE_CHECKED);
            lv_obj_set_style_shadow_opa(navButtons[i], THEME_TOP_BUTTON_SELECTED_SHADOW_OPACITY, LV_STATE_CHECKED);
            lv_obj_set_style_shadow_color(navButtons[i], lv_color_hex(THEME_TOP_BUTTON_SELECTED_SHADOW_COLOR), LV_STATE_CHECKED);
            lv_obj_set_style_shadow_offset_y(navButtons[i], THEME_TOP_BUTTON_SELECTED_SHADOW_OFFSET_Y, LV_STATE_CHECKED);
        #endif
        lv_obj_set_style_bg_opa(navButtons[i], 255, LV_STATE_CHECKED);
        #ifdef THEME_TOP_BUTTON_BCHECKED_ONLY
            lv_obj_set_style_border_width(navButtons[i], 0, 0);
            lv_obj_set_style_border_width(navButtons[i], THEME_TOP_BUTTON_BWIDTH, LV_STATE_CHECKED);
        #endif

        //create the name
        lv_obj_t *label = lv_label_create(navButtons[i]);
        lv_label_set_text(label, TABNAMES[i]);
        lv_obj_set_style_text_color(label, lv_color_hex(THEME_TOP_BUTTON_TEXT_COLOR), 0);
        lv_obj_set_style_text_font(label, THEME_TOP_BUTTON_TEXT_SIZE, 0);
        lv_obj_center(label);
    }

    for(uint32_t i = 0; i < TABCOUNT; i++){
        //create the pages
        pages[i] = lv_obj_create(activeScreen);

        lv_obj_set_width(pages[i], lv_pct(100));
        lv_obj_set_flex_grow(pages[i], 1);
        lv_obj_set_style_bg_opa(pages[i], 0, 0);
        lv_obj_set_flex_flow(pages[i], LV_FLEX_FLOW_COLUMN);
        lv_obj_set_hidden(pages[i], true);
    }
    
}

//initialize styles and fonts
void init(lv_obj_t *activeScreen){
    
    fontSmall = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_SMALL_SIZE);
    fontMid = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_MID_SIZE);
    fontLarge = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_LARGE_SIZE);

    lv_style_init(&buttonTopBar);
    lv_style_set_bg_color(&buttonTopBar, lv_color_hex(THEME_TOP_BUTTON_COLOR));
    lv_style_set_bg_opa(&buttonTopBar, THEME_TOP_BUTTON_OPACITY);
    lv_style_set_radius(&buttonTopBar, THEME_TOP_BUTTON_RADIUS);
    #ifndef THEME_TOP_BUTTON_NO_BORDER
        lv_style_set_border_width(&buttonTopBar, THEME_TOP_BUTTON_BWIDTH);
    #endif
    lv_style_set_border_color(&buttonTopBar, lv_color_hex(THEME_TOP_BUTTON_BCOLOR));
    lv_style_set_border_opa(&buttonTopBar, THEME_TOP_BUTTON_BOPACITY);
    lv_style_set_width(&buttonTopBar, LV_SIZE_CONTENT);
    lv_style_set_min_width(&buttonTopBar, THEME_TOP_BUTTON_MIN_WIDTH);
    lv_style_set_min_height(&buttonTopBar, THEME_TOP_BUTTON_MIN_HEIGHT);
    initScreen(activeScreen);

    createNav(activeScreen);
    //init homescreen
    homeScreen = lv_obj_create(activeScreen);

    lv_obj_set_width(homeScreen, lv_pct(100));
    lv_obj_set_flex_grow(homeScreen, 1);
    lv_obj_set_style_bg_opa(homeScreen, 0, 0);
    lv_obj_set_flex_flow(homeScreen, LV_FLEX_FLOW_COLUMN);
}

//placeholder
void createHomeScreen(lv_obj_t *activeScreen){
    
    for(int i = 0; i < TABCOUNT; i++){
        lv_obj_set_flex_align(pages[i], LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_t *title = lv_label_create(pages[i]);
        lv_label_set_text_fmt(title, "%s Screen Content", TABNAMES[i]);
    }

    lv_obj_t *title = lv_label_create(homeScreen);
    lv_label_set_text(title, "home");
    lv_obj_set_flex_align(homeScreen, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

}

int main(){
    #ifdef _WIN32
        _putenv("SDL_WINDOWS_DPI_AWARENESS=permonitorv2");
    #endif
    //initialize lvgl
    lv_init();

    #ifndef FORLINUX
        //create a small preview window
        lv_display_t * disp = lv_sdl_window_create(1080, 720);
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

        //hide the typing cursor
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
        lv_obj_t *cursor = nullptr;

        #ifdef MOUSE
            //create the mouse object
            //lv_layer_sys makes it on top of all the elements
            cursor = lv_image_create(lv_layer_sys());
            lv_image_set_src(cursor, LV_SYMBOL_UP);

            //create the indev
            static lv_indev_t * mouseIndev = nullptr;

            //hide the mouse until first used
            lv_obj_set_hidden(cursor, true);
        #endif

        //bind inputs automatically
        //should detect a touchscreen (and other inputs) if one exists
        lv_result_t res = lv_evdev_discovery_start([](lv_indev_t *indev, lv_evdev_type_t type, void *user_data){
            if(type == LV_EVDEV_TYPE_REL){
                #ifdef MOUSE
                    if(mouseIndev == nullptr){mouseIndev = indev;};
                    lv_indev_set_cursor(indev, (lv_obj_t *)user_data);

                    lv_indev_add_event_cb(indev, [](lv_event_t * event){
                        //get cursor and device objects
                        lv_obj_t *cursor = (lv_obj_t *)lv_event_get_user_data(event);
                        lv_indev_t *dev = (lv_indev_t *)lv_event_get_target(event);

                        //check if the mouse you disconnected was the one controling the indev
                        if(dev == mouseIndev){
                            //hide and clear the indev
                            lv_obj_set_hidden(cursor, true);
                            mouseIndev = nullptr;
                        }
                    }, LV_EVENT_DELETE, user_data);
                #endif
            }
        }, cursor);

        #ifdef DEBUG
            if (res != LV_RESULT_OK){ debug("evdev discovery failed"); return 1;};
        #endif
    #endif

    //get the active screen
    lv_obj_t *activeScreen = lv_screen_active(); 
    init(activeScreen);
    createHomeScreen(activeScreen);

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

        uint32_t time_till_next = 16;
        if(isActive){
            //pass it lvgl time handler every frame so it can see the time
            time_till_next = lv_timer_handler();
            if(time_till_next > 10'000) time_till_next = 10'000;

            //show mouse if mouse moved
            #ifdef MOUSE
                    if(lv_obj_is_hidden(cursor) && mouseIndev != nullptr){
                        lv_point_t point;
                        lv_indev_get_point(mouseIndev, &point);
                        if(point.x != 0 || point.y != 0){ lv_obj_set_hidden(cursor, false); }
                    }
            #endif
            }
        //sleep
        std::this_thread::sleep_for(std::chrono::milliseconds(time_till_next));
    }
}