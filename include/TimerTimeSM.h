#ifndef TIMERTIMESM_H
#define TIMERTIMESM_H

#include "global.h"
#include "SM.h"
struct ConfigMode_SM; // forward declaration
struct Loop_SM;

struct TimerTime_SM : public stateMachine {
    typedef enum TimerTime_state_t{
        INI,
        TWO_SEC,
        FIVE_SEC,
        TEN_SEC,
        ONE_SEC,
    } TimerTime_state_t;

    unsigned long timerTime = DEFAULT_TURNOFF_TIME_MS;

    TimerTime_SM(int st, const char* SM_name);
    void run(ConfigMode_SM *configModeSM, Loop_SM *loopSM, bool switchPressed);
    void output(NeoPixelConnect *strip) const;
    void state2string(char* strState) const;
};

#endif
