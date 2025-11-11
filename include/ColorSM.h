#ifndef COLORSM_H
#define COLORSM_H

#include "global.h"
#include "SM.h"
struct ConfigMode_SM;

struct Color_SM : public stateMachine {
    typedef enum Color_state_t{
        IDLE,
        COLOR_INI,
        COLOR_VIOLET,
        COLOR_BLUE,
        COLOR_CYAN,
        COLOR_GREEN,
        COLOR_YELLOW,
        COLOR_ORANGE,
        COLOR_WHITE,
    } Color_state_t;

    uint8_t color[3] = {255, 255, 255}; //default color = white

    Color_SM(int st, const char* SM_name);
    void run(ConfigMode_SM *configModeSM, bool switchPressed);
    void output(NeoPixelConnect *strip) const;
    void state2string(char* strState) const;
};

#endif