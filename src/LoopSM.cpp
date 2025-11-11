#include "global.h"
#include "HandleIdle.h"
#include "LoopSM.h"
#include "SupFuncSM.h"
#include "ConfigModeSM.h"

Loop_SM::Loop_SM(int st, const char* SM_name) : stateMachine(st, SM_name) {}

//specific methods
void Loop_SM::run(SupFunc_SM *supFuncSM, Idle_SM* idleSM, bool resetPressed, bool pausePressed) 
{
  // state machine transitions

  handleIdle(this, idleSM, IDLE);

  //config mode
    if(supFuncSM->state == supFuncSM->LONG_PRESS && supFuncSM->hasChangedState) {    // long press detected
      // if already in config mode, go back to previous state
      if(state == CONFIG) {
        newState = preConfigState;
      } 
      else {
        preConfigState = state;
        newState = CONFIG;
      }
      updateState();    // no need to check for other conditions
      return;
    }

  // reset transition, applies to every state
  if(resetPressed && state != CONFIG) {
    newState = GO;
    turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 1;
    // special case: if already in go state, also reset timers (override update SM method)
    if(state == GO) {
      tes = millis();
      tis = 0;    
    }

    updateState();
    return;
  }

  switch(state) {
    case GO:
      if(tis >= timerTime) {
        newState = L1_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 2;
        break;
      }

      if(pausePressed) {
        newState = PAUSE;
        prePauseState = state;
        pauseBlinkNum = MAXIMUM_NUM_NEOPIXELS;
        break;
      }
        
    case L1_OFF:
      if(supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState)  {   // short press detected
        newState = GO;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 1;
        break;
      }    

      if(tis >= timerTime) {
        newState = L2_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 3;
        break;    
      }

      if(pausePressed) {
        newState = PAUSE;
        prePauseState = state;
        pauseBlinkNum = MAXIMUM_NUM_NEOPIXELS - 1;
        break;
      }
    
    case L2_OFF:
      if(supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState)  {   // short press detected
        newState = L1_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 2;
        break;
      }    

      if(tis >= timerTime) {
        newState = L3_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 4;
        break; 
      }

      if(pausePressed) {
        newState = PAUSE;
        prePauseState = state;
        pauseBlinkNum = MAXIMUM_NUM_NEOPIXELS - 2;
        break;
      }

    case L3_OFF:
      if(supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState)  {   // short press detected
        newState = L2_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 3;
        break;
      }    

      if(tis >= timerTime) {
        newState = L4_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 5;
        break;
      }

      if(pausePressed) {
        newState = PAUSE;
        prePauseState = state;
        pauseBlinkNum = MAXIMUM_NUM_NEOPIXELS - 3;
        break;
      }

    case L4_OFF:
      if(supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState)  {   // short press detected
        newState = L3_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 4;
        break;
      }    

      if(tis >= timerTime) {
        newState = L5_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 6;
        break;
      }

      if(pausePressed) {
        newState = PAUSE;
        prePauseState = state;
        pauseBlinkNum = MAXIMUM_NUM_NEOPIXELS - 4;
        break;
      }

    case L5_OFF:
      if(supFuncSM->state == supFuncSM->SHORT_PRESS && supFuncSM->hasChangedState)  {   // short press detected
        newState = L4_OFF;
        turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 5;
        break;
      }    

      if(tis >= timerTime) {
        newState = BLINK_RED;
        break;
      }

      if(pausePressed) {
        newState = PAUSE;
        prePauseState = state;
        pauseBlinkNum = MAXIMUM_NUM_NEOPIXELS - 5;
        break;
      }

    case PAUSE:
      if(pausePressed) 
      {
        newState = prePauseState;
        switch (newState)
        {
          case GO:
            turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 1;
            break;
          case L1_OFF:
            turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 2;
            break;
          case L2_OFF:
            turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 3;
            break;
          case L3_OFF:
            turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 4;
            break;
          case L4_OFF:
            turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 5;
            break;
          case L5_OFF:
            turnOffIndex = MAXIMUM_NUM_NEOPIXELS - 6;
            break;       
        }
      }
  }

  //update state machine
  updateState();
}

void Loop_SM::output(NeoPixelConnect *strip)
{
  switch(state) {
    case GO:
    case L0_OFF:
    case L2_OFF:
    case L3_OFF:
    case L4_OFF:
    case L5_OFF:
      if(turnOffIndex >= 0) {
        for(int i = 0; i < MAXIMUM_NUM_NEOPIXELS; i++) {
          if(i < turnOffIndex)
            strip->neoPixelSetValue(i, ledColor[0], ledColor[1], ledColor[2], true);
          if(i == turnOffIndex) {
            switch(countingEffect) {
              case SWITCH_OFF:
                strip->neoPixelSetValue(i, ledColor[0], ledColor[1], ledColor[2], true);
                break;
              case BLINK_2ND_HALF:
                fx_blink2ndHalf(strip, i, timerTime, DEFAULT_BLINK_INTERVAL_MS);
                break;
              case FADES_OUT:
                fx_fadesOut(strip, i, timerTime);
                break;
            }
          }
          if(i > turnOffIndex)
            strip->neoPixelSetValue(i, 0, 0, 0, true);
        }
      }
      else {
        strip->neoPixelClear(true);
      }
      return;

  }

  //blink all LEDS red at the end
  if(state == BLINK_RED) {
    if(tis % DEFAULT_BLINK_INTERVAL_MS < DEFAULT_BLINK_INTERVAL_MS/2)
      strip->neoPixelFill(255, 0, 0, true);
    else
      strip->neoPixelClear(true);
    return;
  }

  //pause blink
  if(state == PAUSE) {
    for(int i = 0; i < pauseBlinkNum; i++) {
      if(tis % DEFAULT_PAUSEBLINK_INTERVAL_MS < DEFAULT_PAUSEBLINK_INTERVAL_MS/2)
        strip->neoPixelSetValue(i, ledColor[0], ledColor[1], ledColor[2], true);
      else
        strip->neoPixelSetValue(i, 0, 0, 0, true);
    }
    return;
  } 

}

void Loop_SM::state2string(char* strState) const
{
    switch (state)
    {
        case INI:
          strcpy(strState, "INI");
          break;
        case IDLE:
          strcpy(strState, "IDLE");
          break;
        case CONFIG:
          strcpy(strState, "CONFIG");
          break;
        case GO:
          strcpy(strState, "GO");
          break; 
        case L1_OFF:
          strcpy(strState, "L1_OFF");
          break;
        case L2_OFF:
          strcpy(strState, "L2_OFF");
          break;
        case L3_OFF:
          strcpy(strState, "L3_OFF");
          break;
        case L4_OFF:
          strcpy(strState, "L4_OFF");
          break;
        case L5_OFF:
          strcpy(strState, "L5_OFF");
          break;
        case BLINK_RED:
          strcpy(strState, "BLINK_RED");
          break;
        case PAUSE:
          strcpy(strState, "PAUSE");
          break;  
    }
}