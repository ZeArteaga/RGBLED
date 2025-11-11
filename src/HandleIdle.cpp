#include <HandleIdle.h>

void handleIdle(stateMachine* sm, Idle_SM* idleSM, int idleState)
{
  if(idleSM->state == idleSM->IDLE) {
      if(sm->state != idleState) {
        sm->newState = idleState;
        sm->preIdleState = sm->state;
      }
      
      sm->updateState();
      return;
  }
  else if(sm->state == idleState) {
    sm->newState = sm->preIdleState;
    sm->updateState();
    return;
  }
}
