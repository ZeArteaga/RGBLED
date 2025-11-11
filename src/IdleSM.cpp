#include "global.h"
#include "LoopSM.h"
#include "ConfigModeSM.h"
#include "IdleSM.h"
#include <cstdlib>
#include <random>

Idle_SM::Idle_SM(int st, const char* SM_name) : stateMachine(st, SM_name) {}

void Idle_SM::run(Loop_SM *loopSM, ConfigMode_SM *configModeSM, bool *buttons, int numOfButtons)
{
    switch (state)
    {
        case INI:
          if(loopSM->state != loopSM->PAUSE && loopSM->state != loopSM->CONFIG && loopSM->state != loopSM->BLINK_RED) {
              tes = millis();      //reset timer
              break;
          }

          for(int i = 0; i < numOfButtons; i++) {
              if(buttons[i]) {
                tes = millis();      //reset timer          
                break;
              }
          }

          if(tis > timeForIdle) {
            newState = IDLE;
            break;
          }

          break;

        case IDLE:
          for(int i = 0; i < numOfButtons; i++) {
              if(buttons[i]) {
                  newState = INI;
                  break;
              }
          }

          break;
    }

    updateState();
}

void Idle_SM::output(NeoPixelConnect *strip)
{
  if(state == IDLE) {
    unsigned long timeNow = millis();
    if(timeNow - previousTime > generateTime) {
      previousTime = timeNow;

      std::mt19937 generator(micros());
      std::uniform_int_distribution<int> distribution(0, 255);

      // Generate random numbers using the specified seed
      randRcolor = distribution(generator);
      randGcolor = distribution(generator);
      randBcolor = distribution(generator);
      strip->neoPixelSetValue(currentLedIndex, randRcolor, randGcolor, randBcolor, true);
      
      if(currentLedIndex == MAXIMUM_NUM_NEOPIXELS - 1) {
          movingDown = true;
          movingUp = false;
        }
        // Check if reached the bottom
        if(currentLedIndex == 0) {
          movingUp = true;
          movingDown = false;
        }

        // Move the animation up or down based on direction
        if(movingUp)
          currentLedIndex++;
        if(movingDown)
          currentLedIndex--;
      }
  }
}

void Idle_SM::state2string(char* strState) const 
{
  switch (state)
  {
    case INI:
      strcpy(strState, "INI");
      break;
    case IDLE:
      strcpy(strState, "IDLE");
      break;
  }
}