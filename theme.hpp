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
#define THEME_TOP_BUTTON_COLOR 0xFFFFFF
#define THEME_TOP_BUTTON_OPACITY 0
#define THEME_TOP_BUTTON_RADIUS 2

#define THEME_TOP_BUTTON_BWIDTH 2
#define THEME_TOP_BUTTON_BCOLOR 0x000000
#define THEME_TOP_BUTTON_BOPACITY 255

#define THEME_TOP_BUTTON_TEXT_COLOR 0x000000
#define THEME_TOP_BUTTON_TEXT_SIZE THEME_FONT_SMALL

#define THEME_TOP_BUTTON_MIN_WIDTH lv_pct(20)

#define THEME_TOP_BUTTON_SELECTED_COLOR 0xCBCBCB

#define THEME_TOP_COLOR 0xD3D3D3

#define THEME_TOP_PAD_HORIZONTAL 20
#define THEME_TOP_PAD_VERTICAL 12

#define THEME_TOP_X_COLOR 0xDC143C