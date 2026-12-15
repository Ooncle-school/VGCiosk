//define to enable debug features
//#define DEBUG

//define when building for linux
//#define FORLINUX

//define to enable mouse
//only works when sdl is disabled, since sdl needs a mouse
#ifdef FORLINUX
    #define MOUSE
#endif

#ifndef LV_CONF_H
    #define LV_CONF_H

    #ifdef FORLINUX
        
        #ifdef DEBUG

            #define LV_USE_LOG 1
            #define LV_LOG_LEVEL LV_LOG_LEVEL_INFO
            #define LV_LOG_PRINTF 1

        #endif
        
        #define LV_USE_SDL 0
        #define LV_USE_LINUX_FBDEV 1
        #define LV_USE_EVDEV 1
        #define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_XRGB8888
    
    #else

        #define LV_USE_SDL 1
        #define LV_USE_LINUX_FBDEV 0
        #define LV_USE_EVDEV 0

    #endif

    #define LV_BUILD_EXAMPLES 0
    #define LV_BUILD_DEMOS 0
    
    #define LV_USE_THEME_DEFAULT 0
    #define LV_USE_TINY_TTF 1

    #define LV_MEM_SIZE (80 * 1024 * 1024)
    #define LV_DRAW_SW_LAYER_SIMPLE_BUF_SIZE (640 * 1024)   

    #define STBTT_assert(x) ((void)0)

    #define LV_FONT_MONTSERRAT_32 1

#endif