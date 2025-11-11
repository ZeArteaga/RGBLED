#ifndef LOOPS_H
#define LOOPS_H

#include "global.h"
#include "SM.h"
struct SupFunc_SM; // forward declaration
struct ConfigMode_SM;
struct Idle_SM;
#define DEFAULT_PAUSEBLINK_INTERVAL_MS 500

struct Loop_SM : public stateMachine {
  typedef enum Loop_state_t {
    INI,
    IDLE,
    CONFIG,
    GO,
    L1_OFF,
    L2_OFF,
    L3_OFF,
    L4_OFF,
    L5_OFF,
    BLINK_RED,
    PAUSE,
  } Loop_state_t;

  typedef enum CountingEffect_t {
    SWITCH_OFF,
    BLINK_2ND_HALF,
    FADES_OUT,
  } CountingEffect_t;

  int turnOffIndex = MAXIMUM_NUM_NEOPIXELS;
 // int turnOnIndex;
  int countingEffect = SWITCH_OFF;
  int prePauseState = INI;
  int pauseBlinkNum;
  int preConfigState = INI;
  int timerTime = DEFAULT_TURNOFF_TIME_MS;


  Loop_SM(int st, const char* SM_name);
  void run(SupFunc_SM *supFuncSM, Idle_SM* idleSM, bool resetPressed, bool pausePressed);
  void output(NeoPixelConnect *strip);
  void state2string(char* strState) const;  //aux function to convert state (enum) to string
};

#endif