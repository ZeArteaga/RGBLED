#ifndef IDLESM_H
#define IDLESM_H

#include "SM.h"
#define TIME_FOR_IDLE_MS 30000
#define GENERATE_TIME_MS 100
struct Loop_SM;
struct ConfigMode_SM;

struct Idle_SM : public stateMachine {
    typedef enum IdleEffect_state_t{
        INI,
        IDLE,
    } Idle_state_t;

    unsigned long timeForIdle = TIME_FOR_IDLE_MS;
    unsigned long previousTime = 0;
    unsigned long generateTime = GENERATE_TIME_MS;
    bool movingDown = false;
    bool movingUp = true;
    int currentLedIndex = 0;
    int previousLedIndex = 0;
    uint8_t randRcolor;
    uint8_t randGcolor;
    uint8_t randBcolor;

    Idle_SM(int st, const char* SM_name);
    void run(Loop_SM *loopSM, ConfigMode_SM *configModeSM, bool *buttons, int numOfButtons);
    void output(NeoPixelConnect *strip);
    void state2string(char* strState) const;
};

#endif