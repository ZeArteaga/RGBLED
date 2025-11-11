#include "global.h"
#include "HandleIdle.h"
#include "ConfigModeSM.h"
#include "SupFuncSM.h"
#include "LoopSM.h"
#include "IdleSM.h"

ConfigMode_SM::ConfigMode_SM(int st, const char* SM_name) : stateMachine(st, SM_name) {}

void ConfigMode_SM::run(SupFunc_SM *supFuncSM, Idle_SM *idleSM)
{ 
  //idle
  handleIdle(this, idleSM, IDLE);

  //exiting configuration
  if(state != INI) {
    if(supFuncSM->state == supFuncSM->LONG_PRESS && supFuncSM->hasChangedState)
      newState = INI;
  }      

  switch(state) {
    case INI:
      if (supFuncSM->state == supFuncSM->LONG_PRESS && supFuncSM->hasChangedState) {
        newState = TIMER_TIME;
        blinking[0] = true;
        blinking[1] = false;
        blinking[2] = false;    
      }
      break;

    case TIMER_TIME:
      if (supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState) {
        newState = EFFECT;
        blinking[0] = false;
        blinking[1] = true;
        blinking[2] = false;    
      }
      break;

    case EFFECT:
        if (supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState) {
          newState = COLOR;
          blinking[0] = false;
          blinking[1] = false;
          blinking[2] = true;     
        }
        break;

    case COLOR:
        if (supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState) {
          newState = TIMER_TIME;
          blinking[0] = true;
          blinking[1] = false;
          blinking[2] = false;    
        }
        break;
  }

  updateState();
}

void ConfigMode_SM::output(NeoPixelConnect *strip) const
{
  if(state != INI && state != IDLE) {    // if some config mode is active
    for(int i = 0; i<3; i++) {  //check blinking array and set leds accordingly
      if(blinking[i]) {
        if(tis % DEFAULT_BLINK_INTERVAL_MS < DEFAULT_BLINK_INTERVAL_MS/2) 
          strip->neoPixelSetValue(i, 255, 0, 0, true);
        else
          strip->neoPixelSetValue(i, 0, 0, 0, true);
      }
      else {
        strip->neoPixelSetValue(i, 0, 0, 0, true);
      }
    }

    strip->neoPixelSetValue(3, 0, 0, 0, true);
  }
}  

void ConfigMode_SM::state2string(char* strState) const 
{
  switch (state)
  {
    case INI:
      strcpy(strState, "INI");
      break;
    case IDLE:
      strcpy(strState, "IDLE");
      break;  
    case TIMER_TIME:
      strcpy(strState, "TIMER_TIME");   
      break;
    case EFFECT:
      strcpy(strState, "EFFECT"); 
      break;
    case COLOR:
      strcpy(strState, "COLOR");
      break;
  }
}