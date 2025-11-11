#ifndef EFFECTSM_H
#define EFFECTSM_H

#include "global.h"
#include "SM.h"
struct ConfigMode_SM;
struct Loop_SM;

struct Effect_SM : public stateMachine {
    typedef enum Effect_state_t{
        INI,
        SWITCH_OFF,
        BLINK_2ND_HALF,
        FADES_OUT,
    } Effect_state_t;

    Effect_SM(int st, const char* SM_name);
    void run(ConfigMode_SM *configModeSM, Loop_SM *loopSM, bool switchPressed);
    void output(NeoPixelConnect *strip);
    void state2string(char* strState) const;
};

#endif