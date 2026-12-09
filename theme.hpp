#pragma once
#include "lvgl/lvgl.h"

//all colors in hex codes ex: 0xFFFFFF
//all opacities as uint8_t (0-255)
//all sizes in px or %
//for % use lv_pct() ex: lv_pct(10) for 10% (10% of parent container)
//perfer %s over pixel values

//font sizes
//when choosing a font size only choose small mid or large
//update the nums here to change what sizes are loaded
#define THEME_FONT_SMALL_SIZE 14
#define THEME_FONT_MID_SIZE 20
#define THEME_FONT_LARGE_SIZE 32

//choose from these macros
#define THEME_FONT_SMALL fontSmall
#define THEME_FONT_MID fontMid
#define THEME_FONT_LARGE fontLarge

//screen
#define THEME_SCREEN_COLOR 0xFFFFFF

//top bar
#define THEME_TOP_BUTTON_COLOR 0xA6A6A6
#define THEME_TOP_BUTTON_OPACITY 255
#define THEME_TOP_BUTTON_RADIUS 5

#define THEME_TOP_BUTTON_BWIDTH 2
#define THEME_TOP_BUTTON_BCOLOR 0x000000
#define THEME_TOP_BUTTON_BOPACITY 255

#define THEME_TOP_BUTTON_NO_BORDER
#ifndef THEME_TOP_BUTTON_NO_BORDER
    //ifdef then border only appears when checked
    #define THEME_TOP_BUTTON_BCHECKED_ONLY
#endif
#define THEME_TOP_BUTTON_TEXT_COLOR 0x000000
#define THEME_TOP_BUTTON_TEXT_SIZE THEME_FONT_MID

#define THEME_TOP_BUTTON_MIN_WIDTH lv_pct(20)
#define THEME_TOP_BUTTON_MIN_HEIGHT lv_pct(75)

#define THEME_TOP_BUTTON_SELECTED_COLOR 0xFFFFFF

#define THEME_TOP_BUTTON_SELECTED_SHADOW
#ifdef THEME_TOP_BUTTON_SELECTED_SHADOW
    #define THEME_TOP_BUTTON_SELECTED_SHADOW_WIDTH 8
    #define THEME_TOP_BUTTON_SELECTED_SHADOW_OPACITY 100
    #define THEME_TOP_BUTTON_SELECTED_SHADOW_COLOR 0x000000
    #define THEME_TOP_BUTTON_SELECTED_SHADOW_OFFSET_Y 3
#endif

#define THEME_TOP_COLOR 0xD3D3D3
#define THEME_TOP_BORDER_COLOR 0xBBBBBB
#define THEME_TOP_BORDER_WIDTH 2

#define THEME_TOP_PAD_HORIZONTAL 20
#define THEME_TOP_PAD_VERTICAL 12

#define THEME_TOP_HEIGHT lv_pct(10)

#define THEME_TOP_SCREEN_PADDING 20

#define THEME_TOP_X_COLOR 0xDC143C

//width will match height because its a square
#define THEME_TOP_X_HEIGHT lv_pct(90)

//use "height" if you want to base this value off of the height of the x button
//ex: height/3
//cannot be > THEME_TOP_X_HEIGHT
#define THEME_TOP_X_PAD_AMOUNT height/3

#define THEME_TOP_X_LINE_WIDTH 4

#define THEME_SIGNIN_INPUT_LENGTH lv_pct(15)
#define THEME_SIGNIN_INPUT_WIDTH lv_pct(90)
#define THEME_SIGNIN_INPUT_PADDING_WIDTH 10
#define THEME_SIGNIN_INPUT_PADDING_LENGTH 10

#define THEME_SIGNIN_INPUT_DEFAULT_TEXT Enter Name:
#define THEME_SIGNIN_INPUT_FONT THEME_FONT_LARGE

#define THEME_SIGNIN_INPUT_BCOLOR 0xBBBBBB
#define THEME_SIGNIN_INPUT_BTHICKNESS 2