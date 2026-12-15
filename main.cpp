#include <chrono>
#include <thread>
#include "lvgl/lvgl.h"
#include "debug.hpp"
#include "IBMPlexSans-Medium.h"
#include "theme.hpp"
#include <fstream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>
#include <chrono>
#include <format>
#include <filesystem>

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

//helper functions
std::string toLower(std::string string){
    std::transform(string.begin(), string.end(), string.begin(), [](unsigned char c){return std::tolower(c);});
    return string;
}
#define STRINGIFYIMPL(x) #x
#define STRINGIFYMACRO(x) STRINGIFYIMPL(x)

std::vector<std::chrono::local_days> buildNextWeekdays() {

    auto cursor = std::chrono::floor<std::chrono::days>(std::chrono::current_zone()->to_local(std::chrono::system_clock::now()));

    std::vector<std::chrono::local_days> days;

    days.reserve(AMOUNT_OF_DAYS_IN_ADVANCE_RESERVABLE);

    while(static_cast<int>(days.size()) < AMOUNT_OF_DAYS_IN_ADVANCE_RESERVABLE){
        cursor += std::chrono::days{1};
        std::chrono::weekday weekday{cursor};
        if (weekday == std::chrono::Saturday || weekday == std::chrono::Sunday){continue;};
        days.push_back(cursor);
    }
    return days;
}

std::string buildNextWeekdayOptions(const std::vector<std::chrono::local_days>& days) {
    std::string options;
    for (int i = 0; i < days.size(); ++i) {
        if (i > 0) options += '\n';
        options += std::format("{:%A, %m/%d/%y}", days[i]);
    }
    return options;
}

//init the screen
void initScreen(lv_obj_t *activeScreen){
    lv_obj_set_style_bg_color(activeScreen, lv_color_hex(THEME_SCREEN_COLOR), 0);
    lv_obj_set_flex_flow(activeScreen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(activeScreen, 0, 0);
    lv_obj_set_style_pad_row(activeScreen, 0, 0);
}

//load the database of people into a vector
std::vector<std::string> people;
//gets the current dir of vgciosl
std::filesystem::path getExeDir(){
    #ifdef _WIN32
        wchar_t buf[MAX_PATH];
        GetModuleFileNameW(NULL, buf, MAX_PATH);
        return std::filesystem::path(buf).parent_path();
    #else
        return std::filesystem::canonical("/proc/self/exe").parent_path();
    #endif
}
void initPeople(){
    std::ifstream nameDatabase(getExeDir() / "people.txt");
    #ifdef DEBUG
        if(!nameDatabase.is_open()){debug("couldnt open name database"); return;};
    #endif
    std::string line;
    while(std::getline(nameDatabase, line)){
        
        //remove carrige returns from windows
        if(!line.empty() && line.back() == '\r'){
            line.pop_back();
        }

        //find first non commented non blank line
        int firstChar = line.find_first_not_of(" \t");
        if(firstChar == std::string::npos || line.compare(firstChar, 2, "//") == 0){
            continue;
        }
        //remove the whitespace
        int lastChar = line.find_last_not_of(" \t");
        people.emplace_back(line.substr(firstChar, lastChar - firstChar + 1));
    }
}

//fonts
lv_font_t *fontSmall;
lv_font_t *fontMid;
lv_font_t *fontLarge;
lv_font_t *fontLarger;
lv_font_t *fontHuge;

//styles
static lv_style_t buttonTopBar;
static lv_style_t signInOutputBar;
static lv_style_t signInOutputText;
static lv_style_t signInButton;
static lv_style_t signInButtonText;
static lv_style_t signInFormLabelText;
static lv_style_t signInDropdown;
static lv_style_t signInDropdownText;

//home screen
static lv_obj_t *homeScreen;

//signin input
lv_obj_t *signInInput;

//the tabs at the top of the navbar
static constexpr int TABCOUNT = 3;
static constexpr const char *TABNAMES[TABCOUNT] = {"Sign In", "page 2",  "page 3"};
static lv_obj_t *navButtons[TABCOUNT];
static lv_obj_t *pages[TABCOUNT];

bool signInClicked = false;
//these things are for createNav ^

//keyboard
constexpr auto K1 = static_cast<lv_buttonmatrix_ctrl_t>(LV_BUTTONMATRIX_CTRL_POPOVER | 1);
constexpr auto M1  = static_cast<lv_buttonmatrix_ctrl_t>(LV_KEYBOARD_CTRL_BUTTON_FLAGS | 1);
constexpr auto M7 = static_cast<lv_buttonmatrix_ctrl_t>(LV_KEYBOARD_CTRL_BUTTON_FLAGS | 7);

static const char *kb_map_lc[] = {
    "q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "\n",
    "a", "s", "d", "f", "g", "h", "j", "k", "l", LV_SYMBOL_BACKSPACE, "\n",
    "ABC", "z", "x", "c", "v", "b", "n", "m", "-", "'", "\n",
    LV_SYMBOL_LEFT, " ", ".", LV_SYMBOL_RIGHT, ""
};

static const char *kb_map_uc[] = {
    "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "\n",
    "A", "S", "D", "F", "G", "H", "J", "K", "L", LV_SYMBOL_BACKSPACE, "\n",
    "abc", "Z", "X", "C", "V", "B", "N", "M", "-", "'", "\n",
    LV_SYMBOL_LEFT, " ", ".", LV_SYMBOL_RIGHT, ""
};

static const lv_buttonmatrix_ctrl_t kb_ctrl[] = {
    K1, K1, K1, K1, K1, K1, K1, K1, K1, K1,  
    K1, K1, K1, K1, K1, K1, K1, K1, K1, M1,  
    M1, K1, K1, K1, K1, K1, K1, K1, M1, M1,  
    M1, M7, M1, M1                          
};

//avoid warnings about bitwise operations on enums
const lv_style_selector_t secondKeySel = static_cast<lv_style_selector_t>(LV_PART_ITEMS) | LV_STATE_CHECKED;
lv_obj_t *keyboard;
lv_obj_t * initKeyboard(lv_obj_t *screen){
    keyboard = lv_keyboard_create(screen);

    lv_keyboard_set_map(keyboard, LV_KEYBOARD_MODE_TEXT_LOWER, kb_map_lc, kb_ctrl);
    lv_keyboard_set_map(keyboard, LV_KEYBOARD_MODE_TEXT_UPPER, kb_map_uc, kb_ctrl);

    lv_keyboard_set_textarea(keyboard, signInInput);
    lv_obj_set_height(keyboard, THEME_KEYBOARD_HEIGHT);
    lv_obj_set_style_text_font(keyboard, THEME_KEYBOARD_TEXT_SIZE, LV_PART_ITEMS);
    lv_obj_set_style_text_color(keyboard, lv_color_hex(THEME_KEYBOARD_TEXT_COLOR), LV_PART_ITEMS);

    lv_obj_set_style_bg_color(keyboard, lv_color_hex(THEME_KEYBOARD_COLOR), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(keyboard, THEME_KEYBOARD_OPACITY, LV_PART_MAIN);

    lv_obj_set_style_border_color(keyboard, lv_color_hex(THEME_KEYBOARD_BCOLOR), LV_PART_MAIN);
    lv_obj_set_style_border_width(keyboard, THEME_KEYBOARD_BTHICKNESS, LV_PART_MAIN);
    lv_obj_set_style_border_opa(keyboard, THEME_KEYBOARD_BOPACITY, LV_PART_MAIN);

    lv_obj_set_style_pad_ver(keyboard, THEME_KEYBOARD_VERTICAL_PADDING, LV_PART_MAIN);
    lv_obj_set_style_pad_hor(keyboard, THEME_KEYBOARD_HORIZONTAL_PADDING, LV_PART_MAIN);
    lv_obj_set_style_pad_row(keyboard, THEME_KEYBOARD_VERTICAL_PADDING, LV_PART_MAIN);
    lv_obj_set_style_pad_column(keyboard, THEME_KEYBOARD_HORIZONTAL_PADDING, LV_PART_MAIN);

    lv_obj_set_style_radius(keyboard, THEME_KEYBOARD_KEY_RADIUS, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(keyboard, lv_color_hex(THEME_KEYBOARD_KEY_MAIN_COLOR), LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(keyboard, THEME_KEYBOARD_KEY_MAIN_OPACITY, LV_PART_ITEMS);

    lv_obj_set_style_border_color(keyboard, lv_color_hex(THEME_KEYBOARD_KEY_MAIN_BCOLOR), LV_PART_ITEMS);
    lv_obj_set_style_border_width(keyboard, THEME_KEYBOARD_KEY_MAIN_BTHICKNESS, LV_PART_ITEMS);
    lv_obj_set_style_border_opa(keyboard, THEME_KEYBOARD_KEY_MAIN_BOPACITY, LV_PART_ITEMS);

    lv_obj_set_style_bg_color(keyboard, lv_color_hex(THEME_KEYBOARD_KEY_SECOND_COLOR), secondKeySel);
    lv_obj_set_style_bg_opa(keyboard, THEME_KEYBOARD_KEY_SECOND_OPACITY, secondKeySel);

    lv_obj_set_style_border_color(keyboard, lv_color_hex(THEME_KEYBOARD_KEY_SECOND_BCOLOR), secondKeySel);
    lv_obj_set_style_border_width(keyboard, THEME_KEYBOARD_KEY_SECOND_BTHICKNESS, secondKeySel);
    lv_obj_set_style_border_opa(keyboard, THEME_KEYBOARD_KEY_SECOND_BOPACITY, secondKeySel);

    return keyboard;
}

static constexpr int NUMOFRESULTS = 4;
//create the signin page
std::vector<lv_obj_t *> signInBars;
std::vector<lv_obj_t *> signInButtons;
std::vector<lv_obj_t *> signInButtonLabels;
std::vector<lv_obj_t *> signInButtonArrows;
lv_obj_t *signInFormDiv;

static void resetSignInUI(){
    if(signInInput == nullptr) return;

    for(int i = 0; i < signInButtons.size(); i++){
        lv_obj_set_checked(signInButtons[i], false);
        lv_label_set_text(signInButtonArrows[i], LV_SYMBOL_RIGHT);
        lv_obj_set_hidden(signInBars[i], true);
    }
    lv_obj_set_hidden(signInFormDiv, true);
    lv_obj_set_hidden(keyboard, false);

    lv_textarea_set_text(signInInput, "");
}

lv_obj_t *rowsWrap;
static void syncChildToGrandparent(lv_obj_t * child){
    static bool busy = false;
    if(busy) return;
    busy = true;

    lv_obj_t * parent = lv_obj_get_parent(child);
    lv_obj_t * grandparent = lv_obj_get_parent(parent);

    lv_obj_t * anchor = nullptr;
    int n = lv_obj_get_child_count(parent);
    for(int i = 0; i < n; i++){
        lv_obj_t * c = lv_obj_get_child(parent, i);
        if(c != child && !lv_obj_is_hidden(c)){ anchor = c; break; }
    }
    if(!anchor){busy = false; return;};

    lv_obj_update_layout(grandparent);
    lv_obj_align_to(child, anchor, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);
    lv_obj_update_layout(child);

    lv_area_t gp, ch;
    lv_obj_get_coords(grandparent, &gp);
    lv_obj_get_coords(child, &ch);

    int newH = gp.y2 - ch.y1 + 1;
    if(newH < 0) newH = 0;
    lv_obj_set_height(child, newH);

    lv_obj_update_layout(child);               
    lv_obj_refresh_ext_draw_size(parent);      
    lv_obj_invalidate(parent);        
    lv_obj_mark_layout_as_dirty(child);
    lv_obj_mark_layout_as_dirty(rowsWrap);
    lv_obj_update_layout(child);         
    busy = false;
}

static void syncCB(lv_event_t *event){
    lv_obj_t * child = (lv_obj_t *)lv_event_get_user_data(event);
    syncChildToGrandparent(child);
}

void createSignIn(){
     signInInput = lv_textarea_create(pages[0]);

    lv_textarea_set_one_line(signInInput, true);

    lv_obj_set_size(signInInput, THEME_SIGNIN_INPUT_WIDTH, THEME_SIGNIN_INPUT_LENGTH);

    lv_obj_set_style_text_font(signInInput, THEME_SIGNIN_INPUT_FONT, 0);
    lv_obj_set_style_text_color(signInInput, lv_color_hex(THEME_SIGNIN_INPUT_FONT_COLOR), 0);
    lv_textarea_set_placeholder_text(signInInput, STRINGIFYMACRO(THEME_SIGNIN_INPUT_DEFAULT_TEXT));

    lv_obj_set_style_border_width(signInInput, THEME_SIGNIN_INPUT_BTHICKNESS, 0);
    lv_obj_set_style_border_color(signInInput, lv_color_hex(THEME_SIGNIN_INPUT_BCOLOR), 0);

    lv_obj_set_style_pad_hor(signInInput, THEME_SIGNIN_INPUT_PAD_WIDTH, 0);
    lv_obj_set_style_pad_ver(signInInput, THEME_SIGNIN_INPUT_PAD_LENGTH, 0);


    //make the sign in bars
    //spacer so its not touching the search input
    lv_obj_t *spacer = lv_obj_create(pages[0]);
    lv_obj_remove_style_all(spacer);
    lv_obj_set_size(spacer, 1, THEME_SIGNIN_INPUT_SCREEN_PADDING);

    lv_obj_t *signInBarsDiv = lv_obj_create(pages[0]);
    lv_obj_remove_style_all(signInBarsDiv);
    lv_obj_set_scrollable(signInBarsDiv, false);
    lv_obj_set_width(signInBarsDiv, lv_pct(100));
    initKeyboard(pages[0]);
    lv_obj_set_flex_grow(signInBarsDiv, 1);
    lv_obj_update_layout(pages[0]);

    int w = lv_obj_get_width(signInBarsDiv);
    int h = lv_obj_get_height(signInBarsDiv);
    
    lv_obj_set_flex_grow(signInBarsDiv, 0);
    lv_obj_set_size(signInBarsDiv, w, h);
    lv_obj_set_flex_flow(signInBarsDiv, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(signInBarsDiv, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_set_overflow_visible(signInBarsDiv, true);
    lv_obj_set_flex_align(pages[0], LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_update_layout(pages[0]);
    
    std::vector<lv_obj_t *> signInLabels;
    for(int i = 0; i < NUMOFRESULTS; i++){
        signInBars.push_back(lv_obj_create(signInBarsDiv));
        lv_obj_add_style(signInBars[i], &signInOutputBar, 0);
        lv_obj_set_hidden(signInBars[i], true);
        lv_obj_set_height(signInBars[i], lv_pct(100/NUMOFRESULTS));
        lv_obj_set_scrollable(signInBars[i], false);
        
        signInLabels.push_back(lv_label_create(signInBars[i]));
        lv_obj_add_style(signInLabels[i], &signInOutputText, 0);
        
        signInButtons.push_back(lv_button_create(signInBars[i]));
        lv_obj_add_style(signInButtons[i], &signInButton, 0);
        lv_obj_align(signInButtons[i], LV_ALIGN_RIGHT_MID, (-1) * THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_WIDTH_PADDING, 0);
        #ifdef THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_DIFFERENT
            lv_obj_set_style_bg_color(signInButtons[i], lv_color_hex(THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_COLOR), LV_STATE_CHECKED);
            lv_obj_set_style_shadow_width(signInButtons[i], THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_WIDTH, LV_STATE_CHECKED);
            lv_obj_set_style_shadow_opa(signInButtons[i], THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_OPACITY, LV_STATE_CHECKED);
            lv_obj_set_style_shadow_color(signInButtons[i], lv_color_hex(THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_COLOR), LV_STATE_CHECKED);
            lv_obj_set_style_shadow_offset_y(signInButtons[i], THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_SELECTED_SHADOW_OFFSET_Y, LV_STATE_CHECKED);
        #endif

        lv_obj_set_layout(signInButtons[i], LV_LAYOUT_NONE);
        lv_obj_set_style_pad_all(signInButtons[i], 0, 0);
        lv_obj_set_scrollable(signInButtons[i], false);

        signInButtonLabels.push_back(lv_label_create(signInButtons[i]));
        lv_obj_add_style(signInButtonLabels[i], &signInButtonText, 0);
        lv_label_set_text(signInButtonLabels[i], THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_TEXT);
        lv_obj_align(signInButtonLabels[i], LV_ALIGN_CENTER, -10, 0);

        signInButtonArrows.push_back(lv_label_create(signInButtons[i]));
        lv_obj_add_style(signInButtonArrows[i], &signInButtonText, 0);
        lv_label_set_text(signInButtonArrows[i], LV_SYMBOL_RIGHT);
        lv_obj_set_style_align(signInButtonArrows[i], LV_ALIGN_LEFT_MID, 0);
        lv_obj_set_style_x(signInButtonArrows[i], THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_ARROW_PADDING, 0);

        lv_obj_add_event_cb(signInButtons[i], [](lv_event_t *event){
        lv_obj_t *button = lv_event_get_target_obj(event);
        int id = (int)(intptr_t)lv_event_get_user_data(event);
            if(lv_obj_is_checked(button)){
                lv_obj_set_checked(button, false);
                lv_label_set_text(signInButtonArrows[id], LV_SYMBOL_RIGHT);
                for(int j = 0; j < signInButtons.size(); j++){
                    if(j != id){
                        lv_obj_set_checked(signInButtons[j], false);
                        lv_obj_set_hidden(signInBars[j], false);
                    }
                }
                lv_obj_set_hidden(signInFormDiv, true);
                lv_obj_set_hidden(keyboard, false);
                lv_obj_send_event(signInInput, LV_EVENT_VALUE_CHANGED, nullptr);
            }else{
                for(int j = 0; j < signInButtons.size(); j++){
                    if(j != id){
                        lv_obj_set_checked(signInButtons[j], false);
                        lv_label_set_text(signInButtonArrows[j], LV_SYMBOL_RIGHT);
                        lv_obj_set_hidden(signInBars[j], true);
                    }else{
                        lv_obj_set_checked(button, true);
                        lv_label_set_text(signInButtonArrows[j], LV_SYMBOL_DOWN);
                        lv_obj_set_hidden(signInBars[j], false);
                        lv_obj_set_hidden(signInFormDiv, false);
                        lv_obj_set_hidden(keyboard, true);
                    }
                }
                lv_obj_update_layout(pages[0]);
                syncChildToGrandparent(signInFormDiv);
            }
        }, LV_EVENT_CLICKED, (void *)(intptr_t)i);
    }

    signInFormDiv = lv_obj_create(signInBarsDiv);

    lv_obj_set_ignore_layout(signInFormDiv, true);
    lv_obj_set_scrollable(signInFormDiv, false);

    lv_obj_add_event_cb(signInBarsDiv, syncCB, LV_EVENT_SIZE_CHANGED, signInFormDiv);
    lv_obj_add_event_cb(pages[0], syncCB, LV_EVENT_SIZE_CHANGED, signInFormDiv);

    lv_obj_add_event_cb(signInBarsDiv, [](lv_event_t *event){

        lv_obj_t *parent  = (lv_obj_t *)lv_event_get_target(event);
        lv_obj_t *stretch = (lv_obj_t *)lv_event_get_user_data(event);

        lv_area_t p, s;
        lv_obj_get_coords(parent, &p);
        lv_obj_get_coords(stretch, &s);

        int32_t overhang = s.y2 - p.y2;
        if(overhang < 0) overhang = 0;
        lv_event_set_ext_draw_size(event, overhang);

    }, LV_EVENT_REFR_EXT_DRAW_SIZE, signInFormDiv);

    lv_obj_set_width(signInFormDiv, lv_pct(100));
    lv_obj_set_layout(signInFormDiv, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(signInFormDiv, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_hidden(signInFormDiv, true);

    lv_obj_move_background(signInFormDiv);

    lv_obj_set_style_bg_color(signInFormDiv, lv_color_hex(THEME_SIGNIN_OUTPUT_DIV_COLOR), 0);
    lv_obj_set_style_bg_opa(signInFormDiv, THEME_SIGNIN_OUTPUT_DIV_OPACITY, 0);
    lv_obj_set_style_border_width(signInFormDiv, THEME_SIGNIN_OUTPUT_DIV_BTHICKNESS, 0);
    lv_obj_set_style_border_opa(signInFormDiv, THEME_SIGNIN_OUTPUT_DIV_BOPACITY, 0);
    lv_obj_set_style_border_color(signInFormDiv, lv_color_hex(THEME_SIGNIN_OUTPUT_DIV_BCOLOR), 0);
    lv_obj_set_style_radius(signInFormDiv, THEME_SIGNIN_OUTPUT_DIV_RADIUS, 0);
    lv_obj_set_style_pad_all(signInFormDiv, THEME_SIGNIN_OUTPUT_DIV_PAD_HEIGHT, 0);
    lv_obj_set_style_pad_row(signInFormDiv, THEME_SIGNIN_OUTPUT_DIV_RADIUS_PAD_WIDTH, 0);

    lv_obj_set_layout(signInFormDiv, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(signInFormDiv, LV_FLEX_FLOW_COLUMN);

    std::vector<lv_obj_t *> signInFormRows;
    std::vector<lv_obj_t *> signInFormLabels;
    
    //to put rows in so they align evenly
    rowsWrap = lv_obj_create(signInFormDiv);
    lv_obj_remove_style_all(rowsWrap);
    lv_obj_set_width(rowsWrap, lv_pct(100));
    lv_obj_set_flex_grow(rowsWrap, 5);
    lv_obj_set_layout(rowsWrap, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(rowsWrap, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(rowsWrap, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    for(int i = 0; i < 4; i++){
        signInFormRows.push_back(lv_obj_create(rowsWrap));
        lv_obj_remove_style_all(signInFormRows[i]);
        lv_obj_set_width(signInFormRows[i], lv_pct(100));
        lv_obj_set_height(signInFormRows[i], LV_SIZE_CONTENT);
        lv_obj_set_scrollable(signInFormRows[i], false);
        lv_obj_set_layout(signInFormRows[i], LV_LAYOUT_FLEX);
        lv_obj_set_flex_flow(signInFormRows[i], LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(signInFormRows[i], LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

        lv_obj_set_style_pad_column(signInFormRows[i], THEME_SIGNIN_FORM_COLUMN_PADDING, 0);
        lv_obj_set_style_pad_hor(signInFormRows[i], THEME_SIGNIN_FORM_WIDTH_PADDING, 0);
        lv_obj_set_style_pad_ver(signInFormRows[i], THEME_SIGNIN_FORM_HEIGHT_PADDING, 0); 

        signInFormLabels.push_back(lv_label_create(signInFormRows[i]));
        lv_obj_add_style(signInFormLabels[i], &signInFormLabelText, 0);
        lv_obj_set_width(signInFormLabels[i], lv_pct(30));
        if(i == 0){
            lv_label_set_text(signInFormLabels[i], THEME_SIGNIN_FORM_AOT_LABEL_TEXT);
            lv_obj_t *slider = lv_slider_create(signInFormRows[0]);
            lv_slider_set_range(slider, 0, DEFAULT_AMOUNT_OF_TIME_RESERVABLE); 

            lv_obj_set_style_bg_color(slider, lv_color_hex(THEME_SIGNIN_FORM_AOT_SLIDER_COLOR), LV_PART_MAIN);
            lv_obj_set_style_bg_opa(slider, THEME_SIGNIN_FORM_AOT_SLIDER_OPACITY, LV_PART_MAIN);
            lv_obj_set_style_border_color(slider, lv_color_hex(THEME_SIGNIN_FORM_AOT_SLIDER_BCOLOR), LV_PART_MAIN);
            lv_obj_set_style_border_opa(slider, THEME_SIGNIN_FORM_AOT_SLIDER_BOPACITY, LV_PART_MAIN);
            lv_obj_set_style_border_width(slider, THEME_SIGNIN_FORM_AOT_SLIDER_BTHICKNESS, LV_PART_MAIN);
            lv_obj_set_style_radius(slider, LV_RADIUS_CIRCLE, LV_PART_MAIN);


            lv_obj_set_style_bg_color(slider, lv_color_hex(THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_COLOR), LV_PART_INDICATOR);
            lv_obj_set_style_bg_opa(slider, THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_OPACITY, LV_PART_INDICATOR);
            lv_obj_set_style_border_color(slider, lv_color_hex(THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_BCOLOR), LV_PART_INDICATOR);
            lv_obj_set_style_border_opa(slider, THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_BOPACITY, LV_PART_INDICATOR);
            lv_obj_set_style_border_width(slider, THEME_SIGNIN_FORM_AOT_SLIDER_FILLED_BTHICKNESS, LV_PART_INDICATOR);
            lv_obj_set_style_radius(slider, LV_RADIUS_CIRCLE, LV_PART_INDICATOR);

            lv_obj_set_style_bg_color(slider, lv_color_hex(THEME_SIGNIN_FORM_AOT_KNOB_COLOR), LV_PART_KNOB);
            lv_obj_set_style_bg_opa(slider, THEME_SIGNIN_FORM_AOT_KNOB_OPACITY, LV_PART_KNOB);
            lv_obj_set_style_border_color(slider, lv_color_hex(THEME_SIGNIN_FORM_AOT_KNOB_BCOLOR), LV_PART_KNOB);
            lv_obj_set_style_border_opa(slider, THEME_SIGNIN_FORM_AOT_KNOB_BOPACITY, LV_PART_KNOB);
            lv_obj_set_style_border_width(slider, THEME_SIGNIN_FORM_AOT_KNOB_BTHICKNESS, LV_PART_KNOB);
            lv_obj_set_style_radius(slider, LV_RADIUS_CIRCLE, LV_PART_KNOB);
            lv_obj_set_style_pad_all(slider, THEME_SIGNIN_FORM_AOT_KNOB_SIZE, LV_PART_KNOB); 

            lv_obj_set_width(slider, THEME_SIGNIN_FORM_AOT_SLIDER_WIDTH);
            lv_obj_set_height(slider, THEME_SIGNIN_FORM_AOT_SLIDER_LENGTH);
            
            lv_obj_t *minLabel = lv_label_create(signInFormRows[0]);
            lv_obj_set_ignore_layout(minLabel, true);
            lv_label_set_text(minLabel, "0m");
            lv_obj_align_to(minLabel, slider, LV_ALIGN_OUT_LEFT_BOTTOM, -10, 0);

            lv_obj_set_style_text_font(minLabel, THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_FONT, 0);
            lv_obj_set_style_text_color(minLabel, lv_color_hex(THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_FONT_COLOR), 0);

            lv_obj_t *maxLabel = lv_label_create(signInFormRows[0]);
            lv_obj_set_ignore_layout(maxLabel, true);
            lv_label_set_text(maxLabel, STRINGIFYMACRO(DEFAULT_AMOUNT_OF_TIME_RESERVABLE) "m");
            lv_obj_align_to(maxLabel, slider, LV_ALIGN_OUT_RIGHT_BOTTOM, 10, 0);

            lv_obj_set_style_text_font(maxLabel, THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_FONT, 0);
            lv_obj_set_style_text_color(maxLabel, lv_color_hex(THEME_SIGNIN_FORM_AOT_SLIDER_LABEL_FONT_COLOR), 0);


        }else if(i == 1){
            lv_label_set_text(signInFormLabels[i], THEME_SIGNIN_FORM_DEVICE_LABEL_TEXT);

            lv_obj_t *deviceDd = lv_dropdown_create(signInFormRows[1]);
            std::string devicesString = "Select a device";
            for(int i = 0; i < devices.size(); i++){
                devicesString += ("\n" + devices[i].name);
            }
            lv_dropdown_set_options(deviceDd, devicesString.c_str());
            lv_obj_add_style(deviceDd, &signInDropdown, 0);
            lv_obj_add_style(deviceDd, &signInDropdownText, LV_PART_MAIN);
            lv_obj_t * devlist= lv_dropdown_get_list(deviceDd);
            lv_obj_add_style(devlist, &signInDropdownText, LV_PART_MAIN);
            lv_obj_set_style_border_width(devlist, THEME_SIGNIN_FORM_DD_BTHICKNESS, LV_PART_MAIN);
            lv_obj_set_style_border_color(devlist, lv_color_hex(THEME_SIGNIN_FORM_DD_BCOLOR), LV_PART_MAIN);
            lv_obj_set_style_border_opa(devlist, THEME_SIGNIN_FORM_DD_BOPACITY, LV_PART_MAIN);
            lv_obj_set_style_radius(devlist, THEME_SIGNIN_FORM_DD_RADIUS, LV_PART_MAIN);
            lv_obj_set_style_border_post(devlist, true, LV_PART_MAIN);
            lv_obj_set_width(deviceDd,THEME_SIGNIN_FORM_DEVICE_DD_WIDTH);
            lv_obj_set_height(deviceDd, THEME_SIGNIN_FORM_DEVICE_DD_HEIGHT);
            lv_obj_set_style_bg_color(devlist, lv_color_hex(THEME_SIGNIN_FORM_DD_SELECTED_COLOR), (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(devlist, THEME_SIGNIN_FORM_DD_SELECTED_OPACITY, (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);
        }else if(i == 2){
            lv_label_set_text(signInFormLabels[i], THEME_SIGNIN_FORM_EDU_LABEL_TEXT);
            lv_obj_t * eduCheckBox = lv_checkbox_create(signInFormRows[2]);
            lv_obj_set_style_pad_all(eduCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_SIZE, LV_PART_INDICATOR); 
            lv_obj_set_style_bg_color(eduCheckBox, lv_color_hex(THEME_SIGNIN_FORM_RESERVING_CB_COLOR), LV_PART_INDICATOR);
            lv_obj_set_style_bg_opa(eduCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_OPACITY, LV_PART_INDICATOR);
            lv_obj_set_style_border_color(eduCheckBox, lv_color_hex(THEME_SIGNIN_FORM_RESERVING_CB_BCOLOR), LV_PART_INDICATOR);
            lv_obj_set_style_border_width(eduCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_BTHICKNESS, LV_PART_INDICATOR);
            lv_obj_set_style_border_opa(eduCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_BOPACITY, LV_PART_INDICATOR);
            lv_obj_set_style_radius(eduCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_RADIUS, LV_PART_INDICATOR);
            lv_checkbox_set_text(eduCheckBox, "");
            lv_obj_set_style_bg_color(eduCheckBox, lv_color_hex(THEME_SIGNIN_FORM_CB_SELECTED_COLOR), (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            lv_obj_set_style_bg_image_src(eduCheckBox, LV_SYMBOL_OK, (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            lv_obj_set_style_text_color(eduCheckBox, lv_color_hex(THEME_SIGNIN_FORM_CB_CHECK_COLOR), (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            lv_obj_set_style_text_font(eduCheckBox, THEME_SIGNIN_FORM_CB_CHECK_FONT_SIZE, (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            
            lv_obj_t *spacer = lv_obj_create(signInFormRows[2]);
            lv_obj_remove_style_all(spacer);

            lv_obj_set_style_width(spacer, THEME_SIGNIN_FORM_EDU_REASON_SPACER_WIDTH, 0);

            lv_obj_t *reason = lv_textarea_create(signInFormRows[2]);
            lv_textarea_set_one_line(reason, true);

            lv_obj_set_size(reason, THEME_SIGNIN_FORM_EDU_REASON_INPUT_WIDTH, THEME_SIGNIN_FORM_EDU_REASON_INPUT_HEIGHT);

            lv_obj_set_style_text_font(reason, THEME_SIGNIN_FORM_EDU_REASON_INPUT_FONT, 0);
            lv_obj_set_style_text_color(reason, lv_color_hex(THEME_SIGNIN_FORM_EDU_REASON_INPUT_FONT_COLOR), 0);
            lv_textarea_set_placeholder_text(reason, THEME_SIGNIN_FORM_EDU_REASON_INPUT_DEFAULT_TEXT);

            lv_obj_set_style_border_width(reason, THEME_SIGNIN_FORM_EDU_REASON_INPUT_BTHICKNESS, 0);
            lv_obj_set_style_border_color(reason, lv_color_hex(THEME_SIGNIN_FORM_EDU_REASON_INPUT_BCOLOR), 0);
            lv_obj_set_style_border_opa(reason, THEME_SIGNIN_FORM_EDU_REASON_INPUT_BOPACITY, 0);

            lv_obj_set_style_bg_color(reason, lv_color_hex(THEME_SIGNIN_FORM_EDU_REASON_INPUT_COLOR), 0);
            lv_obj_set_style_bg_opa(reason, THEME_SIGNIN_FORM_EDU_REASON_INPUT_OPACITY, 0);
        }else{
            lv_label_set_text(signInFormLabels[i], THEME_SIGNIN_FORM_RESERVING_LABEL_TEXT);

            lv_obj_t * reservingCheckBox = lv_checkbox_create(signInFormRows[3]);
            lv_obj_set_style_pad_all(reservingCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_SIZE, LV_PART_INDICATOR); 
            lv_obj_set_style_bg_color(reservingCheckBox, lv_color_hex(THEME_SIGNIN_FORM_RESERVING_CB_COLOR), LV_PART_INDICATOR);
            lv_obj_set_style_bg_opa(reservingCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_OPACITY, LV_PART_INDICATOR);
            lv_obj_set_style_border_color(reservingCheckBox, lv_color_hex(THEME_SIGNIN_FORM_RESERVING_CB_BCOLOR), LV_PART_INDICATOR);
            lv_obj_set_style_border_width(reservingCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_BTHICKNESS, LV_PART_INDICATOR);
            lv_obj_set_style_border_opa(reservingCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_BOPACITY, LV_PART_INDICATOR);
            lv_obj_set_style_radius(reservingCheckBox, THEME_SIGNIN_FORM_RESERVING_CB_RADIUS, LV_PART_INDICATOR);
            lv_checkbox_set_text(reservingCheckBox, "");
            lv_obj_set_style_bg_color(reservingCheckBox, lv_color_hex(THEME_SIGNIN_FORM_CB_SELECTED_COLOR), (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            lv_obj_set_style_bg_image_src(reservingCheckBox, LV_SYMBOL_OK, (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            lv_obj_set_style_text_color(reservingCheckBox, lv_color_hex(THEME_SIGNIN_FORM_CB_CHECK_COLOR), (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            lv_obj_set_style_text_font(reservingCheckBox, THEME_SIGNIN_FORM_CB_CHECK_FONT_SIZE, (lv_style_selector_t)LV_PART_INDICATOR  | LV_STATE_CHECKED);
            
            lv_obj_t *cbSpacer = lv_obj_create(signInFormRows[3]);
            lv_obj_remove_style_all(cbSpacer);
            lv_obj_set_width(cbSpacer,THEME_SIGNIN_FORM_RESERVING_CB_SPACER_WIDTH);

            lv_obj_t *dateDd = lv_dropdown_create(signInFormRows[3]);
            lv_dropdown_set_options(dateDd, ("Select Date\n" + buildNextWeekdayOptions(buildNextWeekdays())).c_str());
            lv_obj_add_style(dateDd, &signInDropdown, 0);
            lv_obj_add_style(dateDd, &signInDropdownText, LV_PART_MAIN);
            lv_obj_t * dlist= lv_dropdown_get_list(dateDd);
            lv_obj_add_style(dlist, &signInDropdownText, LV_PART_MAIN);
            lv_obj_set_style_border_width(dlist, THEME_SIGNIN_FORM_DD_BTHICKNESS, LV_PART_MAIN);
            lv_obj_set_style_border_color(dlist, lv_color_hex(THEME_SIGNIN_FORM_DD_BCOLOR), LV_PART_MAIN);
            lv_obj_set_style_border_opa(dlist, THEME_SIGNIN_FORM_DD_BOPACITY, LV_PART_MAIN);
            lv_obj_set_style_radius(dlist, THEME_SIGNIN_FORM_DD_RADIUS, LV_PART_MAIN);
            lv_obj_set_style_border_post(dlist, true, LV_PART_MAIN);
            lv_obj_set_width(dateDd,THEME_SIGNIN_FORM_DD_DATE_WIDTH);
            lv_obj_set_height(dateDd, THEME_SIGNIN_FORM_DD_DATE_HEIGHT);
            lv_obj_set_style_bg_color(dlist, lv_color_hex(THEME_SIGNIN_FORM_DD_SELECTED_COLOR), (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(dlist, THEME_SIGNIN_FORM_DD_SELECTED_OPACITY, (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);


            lv_obj_t *dateSpacer = lv_obj_create(signInFormRows[3]);
            lv_obj_remove_style_all(dateSpacer);
            lv_obj_set_width(dateSpacer,THEME_SIGNIN_FORM_DD_DATE_SPACER_WIDTH);

            lv_obj_t *hourDd = lv_dropdown_create(signInFormRows[3]);
            lv_dropdown_set_options(hourDd, "Select Hour\n8 AM\n9 AM\n10 AM\n11 AM\n12 PM\n1 PM\n2 PM\n3 PM");
            lv_obj_add_style(hourDd, &signInDropdown, 0);
            lv_obj_add_style(hourDd, &signInDropdownText, LV_PART_MAIN);
            lv_obj_t * hlist= lv_dropdown_get_list(hourDd);
            lv_obj_add_style(hlist, &signInDropdownText, LV_PART_MAIN);
            lv_obj_set_style_border_width(hlist, THEME_SIGNIN_FORM_DD_BTHICKNESS, LV_PART_MAIN);
            lv_obj_set_style_border_color(hlist, lv_color_hex(THEME_SIGNIN_FORM_DD_BCOLOR), LV_PART_MAIN);
            lv_obj_set_style_border_opa(hlist, THEME_SIGNIN_FORM_DD_BOPACITY, LV_PART_MAIN);
            lv_obj_set_style_radius(hlist, THEME_SIGNIN_FORM_DD_RADIUS, LV_PART_MAIN);
            lv_obj_set_style_border_post(hlist, true, LV_PART_MAIN);
            lv_obj_set_style_bg_color(hlist, lv_color_hex(THEME_SIGNIN_FORM_DD_SELECTED_COLOR), (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(hlist, THEME_SIGNIN_FORM_DD_SELECTED_OPACITY, (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);
            lv_obj_set_width(hourDd,THEME_SIGNIN_FORM_DD_HOURS_WIDTH);
            lv_obj_set_height(hourDd, THEME_SIGNIN_FORM_DD_HOURS_HEIGHT);

            lv_obj_t *minDd = lv_dropdown_create(signInFormRows[3]);
            lv_dropdown_set_options(minDd, "Select Minute\n:00\n:15\n:30\n:45");
            lv_obj_add_style(minDd, &signInDropdown, 0);
            lv_obj_add_style(minDd, &signInDropdownText, LV_PART_MAIN);
            lv_obj_add_style(lv_dropdown_get_list(minDd), &signInDropdownText, LV_PART_MAIN);
            lv_obj_t * mlist= lv_dropdown_get_list(minDd);
            lv_obj_add_style(mlist, &signInDropdownText, LV_PART_MAIN);
            lv_obj_set_style_border_width(mlist, THEME_SIGNIN_FORM_DD_BTHICKNESS, LV_PART_MAIN);
            lv_obj_set_style_border_color(mlist, lv_color_hex(THEME_SIGNIN_FORM_DD_BCOLOR), LV_PART_MAIN);
            lv_obj_set_style_border_opa(mlist, THEME_SIGNIN_FORM_DD_BOPACITY, LV_PART_MAIN);
            lv_obj_set_style_radius(mlist, THEME_SIGNIN_FORM_DD_RADIUS, LV_PART_MAIN);
            lv_obj_set_style_border_post(mlist, true, LV_PART_MAIN);
            lv_obj_set_style_bg_color(mlist, lv_color_hex(THEME_SIGNIN_FORM_DD_SELECTED_COLOR), (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);
            lv_obj_set_style_bg_opa(mlist, THEME_SIGNIN_FORM_DD_SELECTED_OPACITY, (lv_style_selector_t)LV_PART_SELECTED | LV_STATE_CHECKED);
            lv_obj_set_width(minDd,THEME_SIGNIN_FORM_DD_MINUTES_WIDTH);
            lv_obj_set_height(minDd, THEME_SIGNIN_FORM_DD_MINUTES_HEIGHT);
            
        }
    }

    lv_obj_t *confirmRow = lv_obj_create(signInFormDiv);
    lv_obj_remove_style_all(confirmRow);
    lv_obj_set_width(confirmRow, lv_pct(100));
    lv_obj_set_flex_grow(confirmRow, 1);
    lv_obj_set_scrollable(confirmRow, false);
    lv_obj_set_overflow_visible(confirmRow, true);
    lv_obj_set_ext_draw_size(confirmRow, 20);

    lv_obj_t *confirmButton = lv_button_create(confirmRow);
    lv_obj_set_width(confirmButton, THEME_SIGNIN_FORM_CONFIRM_WIDTH);
    lv_obj_set_height(confirmButton, THEME_SIGNIN_FORM_CONFIRM_HEIGHT);
    lv_obj_set_style_bg_color(confirmButton, lv_color_hex(THEME_SIGNIN_FORM_CONFIRM_COLOR), 0);
    lv_obj_set_style_bg_opa(confirmButton, THEME_SIGNIN_FORM_CONFIRM_OPACITY, 0);
    lv_obj_set_style_border_color(confirmButton, lv_color_hex(THEME_SIGNIN_FORM_CONFIRM_BCOLOR), 0);
    lv_obj_set_style_border_width(confirmButton, THEME_SIGNIN_FORM_CONFIRM_BTHICKNESS, 0);
    lv_obj_set_style_border_opa(confirmButton, THEME_SIGNIN_FORM_CONFIRM_BOPACITY, 0);
    lv_obj_set_style_radius(confirmButton, THEME_SIGNIN_FORM_CONFIRM_RADIUS, 0);
    lv_obj_set_style_pad_all(confirmButton, 0, 0);
    lv_obj_align(confirmButton, LV_ALIGN_BOTTOM_RIGHT, (-1)*THEME_SIGNIN_FORM_CONFIRM_SIDE_PADDING, (-1)*THEME_SIGNIN_FORM_CONFIRM_BOTTOM_PADDING);

    lv_obj_t *confirmLabel = lv_label_create(confirmButton);
    lv_label_set_text(confirmLabel, THEME_SIGNIN_FORM_CONFIRM_TEXT);
    lv_obj_set_style_text_color(confirmLabel, lv_color_hex(THEME_SIGNIN_FORM_CONFIRM_TEXT_COLOR), 0);
    lv_obj_set_style_text_font(confirmLabel, THEME_SIGNIN_FORM_CONFIRM_TEXT_SIZE, 0);
    lv_obj_center(confirmLabel);



    lv_obj_add_event_cb(signInInput, [](lv_event_t *event){
        if(people.size() == 0){return;};

        int topOutput[NUMOFRESULTS];
        lv_obj_t *signInInput = lv_event_get_target_obj(event);

        std::vector<lv_obj_t *> signInLabels;
        for(int i = 0; i < signInBars.size(); i++){
            signInLabels.push_back(lv_obj_get_child(signInBars[i], 0));
            if(lv_obj_is_checked(signInButtons[i])){
                lv_obj_set_checked(signInButtons[i], false);
                lv_label_set_text(signInButtonArrows[i], LV_SYMBOL_RIGHT);
            }else{
                lv_obj_set_hidden(signInButtons[i], false);
            }
        }
        lv_obj_set_hidden(signInFormDiv, true);

        //use Jaro–Winkler algorithm to produce results
        std::string input = toLower(lv_textarea_get_text(signInInput));
        if(input == ""){
            for(int i = 0; i < signInBars.size(); i++){
                lv_obj_set_hidden(signInBars[i], true);
            }
            return;
        }
        int inputSize = input.size();
        int peopleSize = people.size();
        std::vector<double> scores; 
        scores.reserve(peopleSize);
        for(int i = 0; i < peopleSize; i++){

            std::string current = toLower(people[i]);
            if(current == input){scores.push_back(1.0f); continue;};
            int currentSize = current.size();
            int window = std::max(0, (std::max(inputSize, currentSize)/2)-1);
            
            std::vector<uint8_t> inputMatched(inputSize, 0);
            std::vector<uint8_t> currentMatched(currentSize, 0);
            int matches = 0;
            for(int k = 0; k < inputSize; k++){

                int start = std::max(0, k - window);
                int end = std::min(currentSize - 1, k + window);

                for(int j = start; j <= end; j++){

                    if(!currentMatched[j] && current[j] == input[k]){
                        inputMatched[k] = 1;
                        currentMatched[j] = 1;
                        matches++;
                        break;
                    }
                }
            }

            if(matches == 0){scores.push_back(0.0f); continue;};

            int currentIndex = 0;
            double mismatches = 0;
            for(int k = 0; k < inputSize; k++){

                if(inputMatched[k] == 0){continue;};
                
                for(; currentMatched[currentIndex] == 0; currentIndex++);

                if(input[k] != current[currentIndex]){mismatches++;};

                currentIndex++;
            }
            mismatches/=2.0f;
            double final = (matches / (double)inputSize + matches / (double)currentSize + (matches - mismatches) / (double)matches)/3.0f;
            int prefix;
            for(prefix = 0; prefix < std::min(std::min(inputSize, currentSize), 4) && (input[prefix] == current[prefix]); prefix++);
            final += (prefix * 0.1 * (1.0 - final));
            scores.push_back(final);
        }

        int count = std::min((int)scores.size(), NUMOFRESULTS); 
        std::vector<int> indicies(peopleSize);
        std::iota(indicies.begin(), indicies.end(), 0);
        std::partial_sort_copy(indicies.begin(), indicies.end(), topOutput, topOutput + count, [&scores](const auto& a, const auto& b){
            return scores[a] > scores[b];
        });

        double minToShow = THEME_SIGNIN_OUTPUT_MIN_SCORE_TO_SHOW_OUTPUT;
        if(input.size() <= THEME_SIGNIN_OUTPUT_SHORT_IS){
            minToShow = THEME_SIGNIN_OUTPUT_MIN_SCORE_TO_SHOW_OUTPUT_SHORT;
        }

        for(int i = 0; i < signInLabels.size(); i++){
            if(i < count){
                if(scores[topOutput[i]] > minToShow){
                    lv_obj_set_hidden(signInBars[i], false);
                    lv_label_set_text(signInLabels[i], people[topOutput[i]].c_str());
                }else{
                    lv_obj_set_hidden(signInBars[i], true);
                }
            }else{
                lv_obj_set_hidden(signInBars[i], true);
            }
        }
    }, LV_EVENT_VALUE_CHANGED, nullptr);
}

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
        for(int i = 0; i < TABCOUNT; i++){
            if(lv_obj_has_state(navButtons[i], LV_STATE_CHECKED)){
                if(i == 0){resetSignInUI();};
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
            lv_obj_t *clickedButton = lv_event_get_target_obj(event);
            int index = lv_obj_get_index(clickedButton) - 1;

            //if the homescreen isnt hidden hide it
            if(!lv_obj_is_hidden(homeScreen)){ 
                lv_obj_set_hidden(homeScreen, true);
                lv_obj_set_hidden(xButton, false);
            }
            
            //set the state
            for(int j = 0; j < TABCOUNT; j++){
                if(j == index){
                    lv_obj_add_state(navButtons[j], LV_STATE_CHECKED);
                    lv_obj_set_hidden(pages[j], false);
                }else{
                    if(j == 0){ resetSignInUI();};
                    lv_obj_remove_state(navButtons[j], LV_STATE_CHECKED);
                    lv_obj_set_hidden(pages[j], true);
                }
            }
            if(index == 0 && !signInClicked){ 
                createSignIn();
                signInClicked = true;
            }
        }, LV_EVENT_CLICKED, xButton);

        //set the style
        lv_obj_add_style(navButtons[i], &buttonTopBar, 0);
        lv_obj_set_style_bg_color(navButtons[i], lv_color_hex(THEME_TOP_BUTTON_SELECTED_COLOR), LV_STATE_CHECKED);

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

    for(int i = 0; i < TABCOUNT; i++){
        //create the pages
        pages[i] = lv_obj_create(activeScreen);

        lv_obj_set_width(pages[i], lv_pct(100));
        lv_obj_set_flex_grow(pages[i], 1);
        lv_obj_set_style_bg_opa(pages[i], 0, 0);
        lv_obj_set_flex_flow(pages[i], LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(pages[i], LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_hidden(pages[i], true);

        lv_obj_set_scrollable(pages[i], false);

        lv_obj_set_style_pad_top(pages[i], THEME_TOP_SCREEN_PADDING, 0);
    }
    
}

//initialize styles and fonts
void init(lv_obj_t *activeScreen){
    
    fontSmall = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_SMALL_SIZE);
    fontMid = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_MID_SIZE);
    fontLarge = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_LARGE_SIZE);
    fontLarger = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_LARGER_SIZE);
    fontHuge = lv_tiny_ttf_create_data(IBMPlexSans_Medium_ttf, IBMPlexSans_Medium_ttf_len, THEME_FONT_HUGE_SIZE);

    fontSmall->fallback = LV_FONT_DEFAULT;
    fontMid->fallback = LV_FONT_DEFAULT;
    fontLarge->fallback = &lv_font_montserrat_32;
    fontHuge->fallback = &lv_font_montserrat_32;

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

    lv_style_init(&signInOutputBar);
    lv_style_set_bg_color(&signInOutputBar, lv_color_hex(THEME_SIGNIN_OUTPUT_COLOR));
    lv_style_set_bg_opa(&signInOutputBar, THEME_SIGNIN_OUTPUT_OPACITY);
    lv_style_set_border_color(&signInOutputBar, lv_color_hex(THEME_SIGNIN_OUTPUT_BCOLOR));
    lv_style_set_border_width(&signInOutputBar, THEME_SIGNIN_OUTPUT_BTHICKNESS);
    lv_style_set_border_opa(&signInOutputBar, THEME_SIGNIN_OUTPUT_BOPACITY);
    lv_style_set_width(&signInOutputBar, THEME_SIGNIN_OUTPUT_WIDTH);

    lv_style_init(&signInOutputText);
    lv_style_set_text_font(&signInOutputText, THEME_SIGNIN_OUTPUT_TEXTSIZE);
    lv_style_set_text_color(&signInOutputText, lv_color_hex(THEME_SIGNIN_OUTPUT_TEXTCOLOR));
    lv_style_set_align(&signInOutputText, LV_ALIGN_LEFT_MID);
    lv_style_set_x(&signInOutputText, THEME_SIGNIN_OUTPUT_TEXTPADDING);

    lv_style_init(&signInButton);
    lv_style_set_bg_color(&signInButton, lv_color_hex(THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_COLOR));
    lv_style_set_bg_opa(&signInButton, THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_OPACITY);
    lv_style_set_border_color(&signInButton, lv_color_hex(THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_BCOLOR));
    lv_style_set_border_width(&signInButton, THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_BTHICKNESS);
    lv_style_set_border_opa(&signInButton, THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_BOPACITY);
    lv_style_set_width(&signInButton, THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_WIDTH);
    lv_style_set_height(&signInButton, THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_HEIGHT);
    lv_style_set_radius(&signInButton, THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_RADIUS);

    lv_style_init(&signInButtonText);
    lv_style_set_text_font(&signInButtonText, THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_TEXT_SIZE);
    lv_style_set_text_color(&signInButtonText, lv_color_hex(THEME_SIGNIN_OUTPUT_SIGNIN_BUTTON_TEXT_COLOR));

    lv_style_init(&signInFormLabelText);
    lv_style_set_text_font(&signInFormLabelText, THEME_SIGNIN_FORM_LABEL_TEXT_STYLE_FONT_SIZE);
    lv_style_set_text_color(&signInFormLabelText, lv_color_hex(THEME_SIGNIN_FORM_LABEL_TEXT_STYLE_COLOR));

    lv_style_init(&signInDropdown);
    lv_style_set_bg_color(&signInDropdown, lv_color_hex(THEME_SIGNIN_FORM_DD_COLOR));
    lv_style_set_bg_opa(&signInDropdown, THEME_SIGNIN_FORM_DD_OPACITY);
    lv_style_set_border_color(&signInDropdown, lv_color_hex(THEME_SIGNIN_FORM_DD_BCOLOR));
    lv_style_set_border_width(&signInDropdown, THEME_SIGNIN_FORM_DD_BTHICKNESS);
    lv_style_set_border_opa(&signInDropdown, THEME_SIGNIN_FORM_DD_BOPACITY);
    lv_style_set_radius(&signInDropdown, THEME_SIGNIN_FORM_DD_RADIUS);

    lv_style_init(&signInDropdownText);
    lv_style_set_text_font(&signInDropdownText, THEME_SIGNIN_FORM_DD_TEXT_SIZE);
    lv_style_set_text_color(&signInDropdownText, lv_color_hex(THEME_SIGNIN_FORM_DD_TEXT_COLOR));

    initScreen(activeScreen);

    createNav(activeScreen);
    //init homescreen
    homeScreen = lv_obj_create(activeScreen);

    lv_obj_set_width(homeScreen, lv_pct(100));
    lv_obj_set_flex_grow(homeScreen, 1);
    lv_obj_set_style_bg_opa(homeScreen, 0, 0);
    lv_obj_set_flex_flow(homeScreen, LV_FLEX_FLOW_COLUMN);

    initPeople();
}

//placeholder
void createHomeScreen(lv_obj_t *activeScreen){
    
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
        lv_display_t * disp = lv_sdl_window_create(1920, 1080);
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