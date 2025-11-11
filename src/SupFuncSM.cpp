#include "global.h"
#include "HandleIdle.h"
#include "SupFuncSM.h"
#include "LoopSM.h"

SupFunc_SM::SupFunc_SM(int st, const char* SM_name) : stateMachine(st, SM_name) {}

void SupFunc_SM::run(Loop_SM *loopSM, Idle_SM* idleSM, bool buttonPressed, bool shortPress)
{
  handleIdle(this, idleSM, IDLE);
  
  switch(state) 
  {  
    case INI:
      if(loopSM->state != loopSM->INI && loopSM->state != loopSM->PAUSE) {
        if(buttonPressed) {
          newState = CHECK;
        }
      }  
      break;
    case CHECK:
      if(tis > LONG_PRESS_MS) {
        newState = LONG_PRESS;
      }
      else if(shortPress)
        newState = SHORT_PRESS;
      break;  

    case SHORT_PRESS:
      if(tis > CYCLE_PERIOD_MS)  //stay in state at least 1 input cycle
        newState = INI; 
      break;
    
    case LONG_PRESS:
      if(tis > CYCLE_PERIOD_MS) 
        newState = INI;
      break;
  }
  
  updateState();
}

void SupFunc_SM::state2string(char* strState) const 
{
  switch (state)
  {
    case INI:
      strcpy(strState, "INI");
      break;
    case IDLE:
      strcpy(strState, "IDLE");
      break;  
    case CHECK:
      strcpy(strState, "CHECK");   
      break;
    case SHORT_PRESS:
      strcpy(strState, "SHORT_PRESS"); 
      break;
    case LONG_PRESS:
      strcpy(strState, "LONG_PRESS");
      break;
  }
}