#ifndef SUPFUNCSM_H
#define SUPFUNCSM_H

#include "SM.h"
struct Loop_SM;
struct Idle_SM;
#define LONG_PRESS_MS 3000

struct SupFunc_SM : public stateMachine {
  typedef enum SupFunc_state_t {
    INI,
    IDLE,
    CHECK,
    SHORT_PRESS,
    LONG_PRESS,
  } SupFunc_state_t;

  SupFunc_SM(int st, const char* SM_name);
  void run(Loop_SM *loopSM, Idle_SM* idleSM, bool buttonPressed, bool shortPress);
  void state2string(char* strState) const;
};

#endif