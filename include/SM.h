#ifndef SM_H
#define SM_H

#include <Arduino.h>
#include "NeoPixelConnect.h"

//state machine structure
struct stateMachine {  
    int state, newState, preIdleState;
    bool hasChangedState;
    const char* name;
    unsigned long fadingTimeStep, fadingPreviousTime;
    int fadingStep;
    unsigned long tes, tis;
    // tes - time entering state
    // tis - time in state
    stateMachine(int st, const char* SM_name);
    void updateState();
    void updateTimeInState();
    void fx_blink2ndHalf(NeoPixelConnect *strip, int index, unsigned long turnOffTime, unsigned long blinkInterval);
    void fx_fadesOut(NeoPixelConnect *strip, int index, unsigned long turnOffTime);
};

#endif