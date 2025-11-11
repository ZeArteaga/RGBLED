#include "TimerTimeSM.h"
#include "ConfigModeSM.h"
#include "LoopSM.h"

TimerTime_SM::TimerTime_SM(int st, const char* SM_name) : stateMachine(st, SM_name) {}

void TimerTime_SM::run(ConfigMode_SM *configModeSM, Loop_SM *loopSM, bool switchPressed)
{
    if(configModeSM->state != configModeSM->TIMER_TIME) {
        this->newState = INI;
        updateState();
        return;
    }

    switch (state)
    {
        case INI:
            if (configModeSM->state == configModeSM->TIMER_TIME) {
                this->newState = ONE_SEC;
                timerTime = 1000;
            }
            break;

        case ONE_SEC:
            if (switchPressed) {
                this->newState = TWO_SEC;
                timerTime = 2000;    
            }
            break;

        case TWO_SEC:
            if (switchPressed) {
                this->newState = FIVE_SEC;
                timerTime = 5000;    
            }  
            break;
        
        case FIVE_SEC:
            if (switchPressed) {
                this->newState = TEN_SEC;
                timerTime = 10000;    
            }  
            break;
        
        case TEN_SEC:
            if (switchPressed) {
                this->newState = ONE_SEC;
                timerTime = 1000;    
            }    
            break;
    }
        
    loopSM->timerTime = timerTime;
    updateState();
}

void TimerTime_SM::output(NeoPixelConnect *strip) const
{
    if(state != INI) {
        if(tis < timerTime)
            strip->neoPixelSetValue(MAXIMUM_NUM_NEOPIXELS - 1, ledColor[0], ledColor[1], ledColor[2], true);
        else
            strip->neoPixelSetValue(MAXIMUM_NUM_NEOPIXELS - 1, 0, 0, 0, true);
    }
}

void TimerTime_SM::state2string(char* strState) const 
{
  switch (state)
  {
    case INI:
      strcpy(strState, "INI");
      break;
    case TWO_SEC:
      strcpy(strState, "TWO_SEC");
      break;
    case FIVE_SEC:
      strcpy(strState, "FIVE_SEC");   
      break;
    case TEN_SEC:
      strcpy(strState, "TEN_SEC"); 
      break;
    case ONE_SEC:
      strcpy(strState, "ONE_SEC");
      break;
  }
}