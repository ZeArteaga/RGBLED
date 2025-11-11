#ifndef CONFIGMODESM_H
#define CONFIGMODESM_H

#include "SM.h"
struct SupFunc_SM; // forward declaration
struct Loop_SM;
struct Idle_SM;

struct ConfigMode_SM : public stateMachine {
    typedef enum ConfigMode_state_t{
        INI,
        IDLE,
        TIMER_TIME,
        EFFECT,
        COLOR,
    } ConfigMode_state_t;

    bool blinking[3];    // timer mode is first

    ConfigMode_SM(int st, const char* SM_name);
    void run(SupFunc_SM *supFuncSM, Idle_SM *idleSM);
    void output(NeoPixelConnect *strip) const;
    void state2string(char* strState) const;
};

#endif