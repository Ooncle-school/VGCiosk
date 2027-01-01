#pragma once
#include "devices.hpp"
#include "lvgl/lvgl.h"

//TODO: combine theme and lv_config or just give it a better name
//because this file is more of a config file than a theme file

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
#define THEME_FONT_LARGER_SIZE 40
#define THEME_FONT_HUGE_SIZE 50

//had to add this here for initPopupStyle
lv_font_t *fontSmall;
lv_font_t *fontMid;
lv_font_t *fontLarge;
lv_font_t *fontLarger;
lv_font_t *fontHuge;

//choose from these macros
//TODO: replace the macro with the actual variable name 
//now that the things are declared in this file
#define THEME_FONT_SMALL fontSmall
#define THEME_FONT_MID fontMid
#define THEME_FONT_LARGE fontLarge
#define THEME_FONT_LARGER fontLarger
#define THEME_FONT_HUGE fontHuge

//screen
#define THEME_SCREEN_COLOR 0xFFFFFF

//top bar
#define THEME_TOP_BUTTON_COLOR 0xA6A6A6
#define THEME_TOP_BUTTON_OPACITY 255
#define THEME_TOP_BUTTON_RADIUS 6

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
#define THEME_TOP_BORDER_WIDTH 3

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

#define THEME_SIGNIN_INPUT_LENGTH 62
#define THEME_SIGNIN_INPUT_WIDTH lv_pct(90)

#define THEME_SIGNIN_INPUT_PAD_WIDTH 10
#define  THEME_SIGNIN_INPUT_PAD_LENGTH 8

//idk why i didnt make this a string but i didnt
#define THEME_SIGNIN_INPUT_DEFAULT_TEXT Enter Name:
#define THEME_SIGNIN_INPUT_FONT THEME_FONT_LARGE
#define THEME_SIGNIN_INPUT_SCREEN_PADDING 20

#define THEME_SIGNIN_INPUT_BCOLOR 0xBBBBBB
#define THEME_SIGNIN_INPUT_BTHICKNESS 2

#define THEME_SIGNIN_INPUT_FONT_COLOR 0x000000

#define THEME_KEYBOARD_HEIGHT lv_pct(40)
#define THEME_KEYBOARD_TEXT_SIZE THEME_FONT_LARGE
#define THEME_KEYBOARD_TEXT_COLOR 0x000000

#define THEME_KEYBOARD_COLOR 0x606060
#define THEME_KEYBOARD_OPACITY 255

#define THEME_KEYBOARD_BCOLOR 0xD6D6D6
#define THEME_KEYBOARD_BTHICKNESS 1
#define THEME_KEYBOARD_BOPACITY 255

#define THEME_KEYBOARD_VERTICAL_PADDING 0
#define THEME_KEYBOARD_HORIZONTAL_PADDING 0

#define THEME_KEYBOARD_KEY_RADIUS 6

#define THEME_KEYBOARD_KEY_MAIN_COLOR 0xEFEFEF
#define THEME_KEYBOARD_KEY_MAIN_OPACITY 255

#define THEME_KEYBOARD_KEY_MAIN_BCOLOR 0x606060
#define THEME_KEYBOARD_KEY_MAIN_BTHICKNESS 3
#define THEME_KEYBOARD_KEY_MAIN_BOPACITY 255

#define THEME_KEYBOARD_KEY_SECOND_COLOR 0xBBBBBB
#define THEME_KEYBOARD_KEY_SECOND_OPACITY 255

#define THEME_KEYBOARD_KEY_SECOND_BCOLOR 0x606060
#define THEME_KEYBOARD_KEY_SECOND_BTHICKNESS 3
#define THEME_KEYBOARD_KEY_SECOND_BOPACITY 255

//double 0-1
#define THEME_SIGNIN_OUTPUT_MIN_SCORE_TO_SHOW_OUTPUT 0.8
#define THEME_SIGNIN_OUTPUT_MIN_SCORE_TO_SHOW_OUTPUT_SHORT 0.6

//how many chars is a short input 
//(<= this amount of chars is short)
//short inputs use the short show score
#define THEME_SIGNIN_OUTPUT_SHORT_IS 3

#define THEME_SIGNIN_OUTPUT_BCOLOR 0xBBBBBB
#define THEME_SIGNIN_OUTPUT_BOPACITY 255
#define THEME_SIGNIN_OUTPUT_BTHICKNESS 2

#define THEME_SIGNIN_OUTPUT_TEXTSIZE THEME_FONT_HUGE
#define THEME_SIGNIN_OUTPUT_TEXTCOLOR 0x000000
#define THEME_SIGNIN_OUTPUT_TEXTPADDING 15

#define THEME_SIGNIN_OUTPUT_COLOR 0xF0F0F0
#define THEME_SIGNIN_OUTPUT_OPACITY 255

#define THEME_SIGNIN_OUTPUT_WIDTH lv_pct(100)

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_COLOR 0xADEBB3
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_OPACITY 255

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_BCOLOR 0x65A66B
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_BOPACITY 255
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_BTHICKNESS 2

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_DIFFERENT
#ifdef THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_DIFFERENT
    #define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_WIDTH 8
    #define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_OPACITY 100
    #define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_COLOR 0x000000
    #define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_OFFSET_Y 3
    #define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_COLOR 0x7CCF84 
#endif

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_HEIGHT lv_pct(80)
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_WIDTH lv_pct(20)
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_WIDTH_PADDING 18

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_RADIUS 8

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_TEXT "Sign In"
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_TEXT_COLOR 0x000000
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_TEXT_SIZE THEME_FONT_LARGE

//aligns from the left edge not the right one for some reason
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_ARROW_PADDING lv_pct(85)

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SIGNEDIN_TEXT "Signed In"
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SIGNEDIN_TEXT_COLOR 0x000000

#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SIGNEDIN_COLOR 0xE2E8F0
#define THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SIGNEDIN_BCOLOR 0xADABB0

//output div is actually signInFormDiv
//TODO: rename that
#define THEME_SIGNIN_OUTPUT_DIV_COLOR 0xA5A5A5
#define THEME_SIGNIN_OUTPUT_DIV_OPACITY 255

#define THEME_SIGNIN_OUTPUT_DIV_BCOLOR 0x999999
#define THEME_SIGNIN_OUTPUT_DIV_BOPACITY 255
#define THEME_SIGNIN_OUTPUT_DIV_BTHICKNESS 1

#define THEME_SIGNIN_OUTPUT_DIV_RADIUS 0

#define THEME_SIGNIN_OUTPUT_DIV_PAD_HEIGHT 16
#define THEME_SIGNIN_OUTPUT_DIV_RADIUS_PAD_WIDTH 12

#define THEME_SIGNIN_FORM_CONFIRM_TEXT "Confirm"
#define THEME_SIGNIN_FORM_CONFIRM_TEXT_COLOR 0x000000
#define THEME_SIGNIN_FORM_CONFIRM_TEXT_SIZE THEME_FONT_LARGER

#define THEME_SIGNIN_FORM_CONFIRM_BCOLOR 0xC9B65B
#define THEME_SIGNIN_FORM_CONFIRM_BOPACITY 255
#define THEME_SIGNIN_FORM_CONFIRM_BTHICKNESS 2

#define THEME_SIGNIN_FORM_CONFIRM_COLOR 0xEDE080
#define THEME_SIGNIN_FORM_CONFIRM_OPACITY 255

#define THEME_SIGNIN_FORM_CONFIRM_WIDTH lv_pct(25)
#define THEME_SIGNIN_FORM_CONFIRM_HEIGHT lv_pct(90)

#define THEME_SIGNIN_FORM_CONFIRM_RADIUS 8

#define THEME_SIGNIN_FORM_CONFIRM_SIDE_PADDING 25
#define THEME_SIGNIN_FORM_CONFIRM_BOTTOM_PADDING 15

//all four labels use this style
#define THEME_SIGNIN_FORM_LABEL_TEXT_STYLE_COLOR 0x000000
#define THEME_SIGNIN_FORM_LABEL_TEXT_STYLE_FONT_SIZE THEME_FONT_LARGER

//internal padding on divs (border to children)
#define THEME_SIGNIN_FORM_WIDTH_PADDING 80
#define THEME_SIGNIN_FORM_HEIGHT_PADDING 0

//children to children
#define THEME_SIGNIN_FORM_COLUMN_PADDING 10

//aot is amount of time
#define THEME_SIGNIN_FORM_AOT_LABEL_TEXT "Amount of Time"

#define THEME_SIGNIN_FORM_AOT_KNOB_BCOLOR 0x000000
#define THEME_SIGNIN_FORM_AOT_KNOB_BOPACITY 255
#define THEME_SIGNIN_FORM_AOT_KNOB_BTHICKNESS 1

#define THEME_SIGNIN_FORM_AOT_KNOB_COLOR 0x8090FF
#define THEME_SIGNIN_FORM_AOT_KNOB_OPACITY 200

#define THEME_SIGNIN_FORM_AOT_KNOB_SIZE 4

#define THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_BCOLOR 0x000000
#define THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_BOPACITY 255
#define THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_BTHICKNESS 1

#define THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_COLOR 0x8090FF
#define THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_OPACITY 255

#define THEME_SIGNIN_FORM_AOT_SLIDER_BCOLOR 0x000000
#define THEME_SIGNIN_FORM_AOT_SLIDER_BOPACITY 255
#define THEME_SIGNIN_FORM_AOT_SLIDER_BTHICKNESS 1

#define THEME_SIGNIN_FORM_AOT_SLIDER_COLOR 0xCCCCCC
#define THEME_SIGNIN_FORM_AOT_SLIDER_OPACITY 255

#define THEME_SIGNIN_FORM_AOT_SLIDER_WIDTH lv_pct(40)
//px
#define THEME_SIGNIN_FORM_AOT_SLIDER_LENGTH 40

#define THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_FONT THEME_FONT_SMALL
#define THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_FONT_COLOR 0x000000

#define THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_AMOUNT_FONT THEME_FONT_LARGE
#define THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_AMOUNT_FONT_COLOR 0x000000

#define THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_AMOUNT_SPACER_SIZE lv_pct(5)

#define THEME_SIGNIN_FORM_DEVICE_LABEL_TEXT "Device"

//devices in the dropdown
device c1{.name = "Computer A", .type = DEVICE_COMPUTER};
device c2{.name = "Computer B", .type = DEVICE_COMPUTER};
device c3{.name = "Computer C", .type = DEVICE_COMPUTER};
device c4{.name = "Computer D", .type = DEVICE_COMPUTER};
device s{.name = "Switch", .type = DEVICE_SWITCH};
std::vector<device> devices{c1, c2, c3, c4, s};

//do we want a tv sign in? what have we decided about that in the certification
//idk how id code that because currently im only letting you sign out one thing at a time
//and the switch also would maybe have to sign out the tv
//so like not for the initial release but maybe for later
//and i really dont want to code that but im probably gonna end up doing it

#define THEME_SIGNIN_FORM_DEVICE_DD_WIDTH lv_pct(25)
#define THEME_SIGNIN_FORM_DEVICE_DD_HEIGHT LV_SIZE_CONTENT

#define THEME_SIGNIN_FORM_EDU_LABEL_TEXT "Non-RDE?"

#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_WIDTH lv_pct(30)
#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_HEIGHT LV_SIZE_CONTENT
#define THEME_SIGNIN_FORM_EDU_REASON_SPACER_WIDTH lv_pct(15)

#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_DEFAULT_TEXT "Reason?"

#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_FONT THEME_FONT_LARGE
#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_FONT_COLOR 0x000000

#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_BCOLOR 0x000000
#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_BTHICKNESS 1
#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_BOPACITY 255

#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_COLOR 0xF6F6F6
#define THEME_SIGNIN_FORM_EDU_REASON_INPUT_OPACITY 255

#define THEME_SIGNIN_FORM_RESERVING_LABEL_TEXT "Reserving?"

//cb is checkbox
#define THEME_SIGNIN_FORM_RESERVING_CB_COLOR 0xDDDDDD
#define THEME_SIGNIN_FORM_RESERVING_CB_OPACITY 255

#define THEME_SIGNIN_FORM_RESERVING_CB_BCOLOR 0x000000
#define THEME_SIGNIN_FORM_RESERVING_CB_BOPACITY 255
#define THEME_SIGNIN_FORM_RESERVING_CB_BTHICKNESS 1

#define THEME_SIGNIN_FORM_RESERVING_CB_SPACER_WIDTH lv_pct(3)

//cb is a square. lv_pct based on height. must be px
#define THEME_SIGNIN_FORM_RESERVING_CB_SIZE 20

#define THEME_SIGNIN_FORM_RESERVING_CB_RADIUS 5

#define THEME_SIGNIN_FORM_CB_SELECTED_COLOR 0xDDDDDD

#define THEME_SIGNIN_FORM_CB_CHECK_COLOR 0x000000

#define THEME_SIGNIN_FORM_CB_CHECK_FONT_SIZE THEME_FONT_LARGE

#define THEME_SIGNIN_FORM_GREYED_OUT_COLOR 0x888888
#define THEME_SIGNIN_FORM_GREYED_OUT_BCOLOR 0x666666
#define THEME_SIGNIN_FORM_GREYED_OUT_TCOLOR 0x444444

//dd is dropdown
#define THEME_SIGNIN_FORM_DD_TEXT_SIZE THEME_FONT_LARGE
#define THEME_SIGNIN_FORM_DD_TEXT_COLOR 0x000000

#define THEME_SIGNIN_FORM_DD_MINUTES_WIDTH lv_pct(15)
#define THEME_SIGNIN_FORM_DD_HOURS_WIDTH lv_pct(15)
#define THEME_SIGNIN_FORM_DD_DATE_WIDTH lv_pct(25)
#define THEME_SIGNIN_FORM_DD_DATE_SPACER_WIDTH lv_pct(3)

#define THEME_SIGNIN_FORM_DD_MINUTES_HEIGHT LV_SIZE_CONTENT
#define THEME_SIGNIN_FORM_DD_HOURS_HEIGHT LV_SIZE_CONTENT
#define THEME_SIGNIN_FORM_DD_DATE_HEIGHT LV_SIZE_CONTENT

#define THEME_SIGNIN_FORM_DD_BCOLOR 0x000000
#define THEME_SIGNIN_FORM_DD_BTHICKNESS 1
#define THEME_SIGNIN_FORM_DD_BOPACITY 255

#define THEME_SIGNIN_FORM_DD_COLOR 0xEEEEEE
#define THEME_SIGNIN_FORM_DD_OPACITY 255
#define THEME_SIGNIN_FORM_DD_RADIUS 5

#define THEME_SIGNIN_FORM_DD_SELECTED_COLOR 0xDDDDDD
#define THEME_SIGNIN_FORM_DD_SELECTED_OPACITY 255

struct popupStyle{
    int padFromScreenTop;
    lv_color_t backdropColor;
    uint8_t backdropOpacity;
    int popupSizeX;
    int popupSizeY;
    int padSides;
    int padRow;
    lv_color_t color;
    uint8_t opacity;
    lv_color_t bColor;
    int bThickness;
    uint8_t bOpacity;
    int radius;
    int headerSizeX;
    int headerSizeY;
    std::string title;
    lv_font_t *titleFont;
    lv_color_t titleColor;
    int closeButtonX;
    int closeButtonY;
    int closeButtonPad;
    int closeButtonLineWidth;
    lv_color_t closeButtonColor;
    int textInputX;
    int textInputY;
    std::string placeholderText;
    lv_font_t *textInputFont;
    lv_color_t textInputFontColor;
    lv_color_t textInputColor;
    uint8_t textInputOpacity;
    lv_color_t textInputBColor;
    uint8_t textInputBOpacity;
    int textInputBThickness;
    lv_font_t *confirmLabelFont;
    lv_color_t confirmLabelFontColor;
    std::string confirmLabelText;
    int confirmButtonX;
    int confirmButtonY;
    lv_color_t confirmButtonColor;
    uint8_t confirmButtonOpacity;
    lv_color_t confirmButtonBColor;
    uint8_t confirmButtonBOpacity;
    int confirmButtonBThickness;
    int confirmButtonRadius;
    bool hasTextInput;
};

static popupStyle THEME_SIGNIN_FORM_EDU_POPUP;
static popupStyle THEME_SIGNIN_FORM_QUEUE_POPUP;
//it needs the fonts to exist because it isnt a macro
void initPopupStyles(){
    THEME_SIGNIN_FORM_EDU_POPUP.padFromScreenTop = lv_pct(15);
    THEME_SIGNIN_FORM_EDU_POPUP.backdropColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_EDU_POPUP.backdropOpacity = 75;
    THEME_SIGNIN_FORM_EDU_POPUP.popupSizeX = lv_pct(50);
    THEME_SIGNIN_FORM_EDU_POPUP.popupSizeY = lv_pct(35);
    THEME_SIGNIN_FORM_EDU_POPUP.padSides = 10;
    THEME_SIGNIN_FORM_EDU_POPUP.padRow = 50;
    THEME_SIGNIN_FORM_EDU_POPUP.color = lv_color_hex(0xCCCCCC);
    THEME_SIGNIN_FORM_EDU_POPUP.opacity = 255;
    THEME_SIGNIN_FORM_EDU_POPUP.bColor = lv_color_hex(0x00000);
    THEME_SIGNIN_FORM_EDU_POPUP.bThickness = 1;
    THEME_SIGNIN_FORM_EDU_POPUP.bOpacity = 255;
    THEME_SIGNIN_FORM_EDU_POPUP.radius = 7;
    THEME_SIGNIN_FORM_EDU_POPUP.headerSizeX = lv_pct(100);
    THEME_SIGNIN_FORM_EDU_POPUP.headerSizeY = LV_SIZE_CONTENT;
    THEME_SIGNIN_FORM_EDU_POPUP.title = "Enter Reason";
    THEME_SIGNIN_FORM_EDU_POPUP.titleFont = THEME_FONT_HUGE; 
    THEME_SIGNIN_FORM_EDU_POPUP.titleColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_EDU_POPUP.closeButtonX = 36;
    THEME_SIGNIN_FORM_EDU_POPUP.closeButtonY = 36;
    THEME_SIGNIN_FORM_EDU_POPUP.closeButtonPad = 4;
    THEME_SIGNIN_FORM_EDU_POPUP.closeButtonLineWidth = 4;
    THEME_SIGNIN_FORM_EDU_POPUP.closeButtonColor = lv_color_hex(0xDC143C);
    THEME_SIGNIN_FORM_EDU_POPUP.textInputX = lv_pct(90);
    THEME_SIGNIN_FORM_EDU_POPUP.textInputY = LV_SIZE_CONTENT;
    THEME_SIGNIN_FORM_EDU_POPUP.placeholderText = "Reason?";
    THEME_SIGNIN_FORM_EDU_POPUP.textInputFont = THEME_FONT_LARGER;
    THEME_SIGNIN_FORM_EDU_POPUP.textInputFontColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_EDU_POPUP.textInputColor = lv_color_hex(0xDDDDDD);
    THEME_SIGNIN_FORM_EDU_POPUP.textInputOpacity = 255;
    THEME_SIGNIN_FORM_EDU_POPUP.textInputBColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_EDU_POPUP.textInputBOpacity = 255;
    THEME_SIGNIN_FORM_EDU_POPUP.textInputBThickness = 1;
    THEME_SIGNIN_FORM_EDU_POPUP.confirmLabelFont = THEME_FONT_LARGER; 
    THEME_SIGNIN_FORM_EDU_POPUP.confirmLabelFontColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_EDU_POPUP.confirmLabelText = "Confirm";
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonX = lv_pct(90);
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonY = lv_pct(25);
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonColor = lv_color_hex(0x55CC55);
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonOpacity = 255;
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonBColor = lv_color_hex(0x009900);
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonBOpacity = 255;
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonBThickness = 1;
    THEME_SIGNIN_FORM_EDU_POPUP.confirmButtonRadius = 7;


    THEME_SIGNIN_FORM_QUEUE_POPUP.padFromScreenTop = lv_pct(15);
    THEME_SIGNIN_FORM_QUEUE_POPUP.backdropColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_QUEUE_POPUP.backdropOpacity = 75;
    THEME_SIGNIN_FORM_QUEUE_POPUP.popupSizeX = lv_pct(50);
    THEME_SIGNIN_FORM_QUEUE_POPUP.popupSizeY = lv_pct(35);
    THEME_SIGNIN_FORM_QUEUE_POPUP.padSides = 10;
    THEME_SIGNIN_FORM_QUEUE_POPUP.padRow = 50;
    THEME_SIGNIN_FORM_QUEUE_POPUP.color = lv_color_hex(0xCCCCCC);
    THEME_SIGNIN_FORM_QUEUE_POPUP.opacity = 255;
    THEME_SIGNIN_FORM_QUEUE_POPUP.bColor = lv_color_hex(0x00000);
    THEME_SIGNIN_FORM_QUEUE_POPUP.bThickness = 1;
    THEME_SIGNIN_FORM_QUEUE_POPUP.bOpacity = 255;
    THEME_SIGNIN_FORM_QUEUE_POPUP.radius = 7;
    THEME_SIGNIN_FORM_QUEUE_POPUP.headerSizeX = lv_pct(100);
    THEME_SIGNIN_FORM_QUEUE_POPUP.headerSizeY = LV_SIZE_CONTENT;
    //see main.cpp for title
    THEME_SIGNIN_FORM_QUEUE_POPUP.title = "";
    THEME_SIGNIN_FORM_QUEUE_POPUP.titleFont = THEME_FONT_HUGE; 
    THEME_SIGNIN_FORM_QUEUE_POPUP.titleColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_QUEUE_POPUP.closeButtonX = 36;
    THEME_SIGNIN_FORM_QUEUE_POPUP.closeButtonY = 36;
    THEME_SIGNIN_FORM_QUEUE_POPUP.closeButtonPad = 4;
    THEME_SIGNIN_FORM_QUEUE_POPUP.closeButtonLineWidth = 4;
    THEME_SIGNIN_FORM_QUEUE_POPUP.closeButtonColor = lv_color_hex(0xDC143C);
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputX = lv_pct(90);
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputY = LV_SIZE_CONTENT;
    THEME_SIGNIN_FORM_QUEUE_POPUP.placeholderText = "";
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputFont = THEME_FONT_LARGER;
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputFontColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputColor = lv_color_hex(0xDDDDDD);
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputOpacity = 255;
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputBColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputBOpacity = 255;
    THEME_SIGNIN_FORM_QUEUE_POPUP.textInputBThickness = 1;
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmLabelFont = THEME_FONT_LARGER; 
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmLabelFontColor = lv_color_hex(0x000000);
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmLabelText = "Yes";
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonX = lv_pct(90);
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonY = lv_pct(25);
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonColor = lv_color_hex(0x55CC55);
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonOpacity = 255;
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonBColor = lv_color_hex(0x009900);
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonBOpacity = 255;
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonBThickness = 1;
    THEME_SIGNIN_FORM_QUEUE_POPUP.confirmButtonRadius = 7;
}

#define THEME_SIGN_IN_FORM_ERROR_TEXT_COLOR 0xFF0000
#define THEME_SIGN_IN_FORM_ERROR_TEXT_SIZE THEME_FONT_LARGE
#define THEME_SIGN_IN_FORM_ERROR_SPACING 20

//keep non-theme stuff at the bottom
#define AMOUNT_OF_DAYS_IN_ADVANCE_RESERVABLE 3
#define DEFAULT_AMOUNT_OF_TIME_RESERVABLE 30
#define RESERVING_ADDITIONAL_MINUTES 30
//question, does non-rde get extra time? 
//i think we had discussed this but i dont remember
//i dont think so so im not gonna add it 
//but its easy to add if we need to

//also, should there be a minimum amount of time?
//ill set it to 5 rn, but i also dont remember
//when we were discussing this
#define MIN_TIME_RESERVABLE 5