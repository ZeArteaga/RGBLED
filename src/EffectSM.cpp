#include "global.h"
#include "EffectSM.h"
#include "ConfigModeSM.h"
#include "LoopSM.h"

Effect_SM::Effect_SM(int st, const char* SM_name) : stateMachine(st, SM_name) {}

void Effect_SM::run(ConfigMode_SM *configModeSM, Loop_SM *loopSM, bool switchPressed)
{
    if(configModeSM->state != configModeSM->EFFECT) {
        this->newState = INI;
        updateState();
        return;
    }

    switch (state)
    {
        case INI:
            if (configModeSM->state == configModeSM->EFFECT) {
                this->newState = SWITCH_OFF;
                loopSM->countingEffect = loopSM->SWITCH_OFF;
            }
            break;

        case SWITCH_OFF:
            if (switchPressed) {
                this->newState = BLINK_2ND_HALF;
                loopSM->countingEffect = loopSM->BLINK_2ND_HALF;
            }
            break;

        case BLINK_2ND_HALF:
            if (switchPressed) {
                this->newState = FADES_OUT;
                loopSM->countingEffect = loopSM->FADES_OUT;   
            }  
            break;
        
        case FADES_OUT:
            if (switchPressed) {
                this->newState = SWITCH_OFF;
                loopSM->countingEffect = loopSM->SWITCH_OFF;
            }  
            break;
    }
    
    updateState();
}

void Effect_SM::output(NeoPixelConnect *strip)
{
    if(state != INI) {
        switch(state) {
            case SWITCH_OFF:
                if(tis <= DEFAULT_TURNOFF_TIME_MS)
                    strip->neoPixelSetValue(MAXIMUM_NUM_NEOPIXELS - 1, ledColor[0], ledColor[1], ledColor[2]);
                else
                    strip->neoPixelSetValue(MAXIMUM_NUM_NEOPIXELS - 1, 0, 0, 0);    
                break;

            case BLINK_2ND_HALF:
                fx_blink2ndHalf(strip, MAXIMUM_NUM_NEOPIXELS - 1, DEFAULT_TURNOFF_TIME_MS, DEFAULT_BLINK_INTERVAL_MS);
                break;
                
            case FADES_OUT:
                fx_fadesOut(strip, MAXIMUM_NUM_NEOPIXELS - 1, DEFAULT_TURNOFF_TIME_MS);
                break;
        }        
    }
}    

void Effect_SM::state2string(char* strState) const 
{
  switch (state)
  {
    case INI:
      strcpy(strState, "INI");
      break;
    case SWITCH_OFF:
      strcpy(strState, "SWITCH_OFF");
      break;
    case BLINK_2ND_HALF:
      strcpy(strState, "BLINK_2ND_HALF");   
      break;
    case FADES_OUT:
      strcpy(strState, "FADES_OUT"); 
      break;
  }
}