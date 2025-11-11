#include "global.h"
#include "SM.h"

stateMachine::stateMachine(int st, const char* SM_name) : name(SM_name)
{
      state = st;
      tes = millis();
      tis = millis() - tes;
}

void stateMachine::updateState()    // returns 1 if state changed, else 0
{
    if (state != newState) {  // if the state changed tis is reset
        state = newState;
        tes = millis();
        updateTimeInState();
        hasChangedState = true;
        fadingStep = 0;    
    }
    else 
        hasChangedState = false;
}

void stateMachine::updateTimeInState() 
{
    tis = millis() - tes;
}

void stateMachine::fx_fadesOut(NeoPixelConnect *strip, int index, unsigned long turnOffTime)
{
    float r = ledColor[0] / 100.0;
    float g = ledColor[1] / 100.0;
    float b = ledColor[2] / 100.0;
    fadingTimeStep = turnOffTime / 100;
    unsigned long currentTime = millis();

    if (currentTime - fadingPreviousTime >= fadingTimeStep) {
        fadingPreviousTime = currentTime;
    
        if (fadingStep <= 100) {
            // Decrement light intensity during each step
            strip->neoPixelSetValue(index, ledColor[0] - fadingStep * r, ledColor[1] - fadingStep * g, ledColor[2] - fadingStep * b);
            fadingStep++;
        }
        else {
            // Reset step (for config preview)
            fadingStep = 0;
        }
    }
}

void stateMachine::fx_blink2ndHalf(NeoPixelConnect *strip, int index, unsigned long turnOffTime, unsigned long blinkInterval)
{
    unsigned long elapsedTime = tis % turnOffTime;
    if(elapsedTime < turnOffTime/2)
        strip->neoPixelSetValue(index, ledColor[0], ledColor[1], ledColor[2]);
    else {
        unsigned long elapsedTime2ndHalf = elapsedTime - turnOffTime/2;
        if(elapsedTime2ndHalf % blinkInterval < blinkInterval/2)
            strip->neoPixelSetValue(index, ledColor[0], ledColor[1], ledColor[2]);
        else
            strip->neoPixelSetValue(index, 0, 0, 0);    
    }    
}

