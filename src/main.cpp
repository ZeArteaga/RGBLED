#include "global.h"
#include "LoopSM.h"
#include "SupFuncSM.h"
#include "ConfigModeSM.h"
#include "TimerTimeSM.h"
#include "EffectSM.h"
#include "ColorSM.h"
#include "IdleSM.h"

uint8_t ledColor[3] = {255, 255, 255};  //extern variable (global.h) definition  
typedef unsigned long ulong;

//initialize state machines
Loop_SM loopSM = Loop_SM(Loop_SM::INI, "Loop");
SupFunc_SM supFuncSM = SupFunc_SM(SupFunc_SM::INI, "SupFunc");
ConfigMode_SM configModeSM = ConfigMode_SM(ConfigMode_SM::INI, "ConfigMode");
TimerTime_SM timerTimeSM = TimerTime_SM(TimerTime_SM::INI, "TimerTime");
Color_SM colorSM = Color_SM(Color_SM::COLOR_INI, "Color");
Effect_SM effectSM = Effect_SM(Effect_SM::INI, "Effect");
Idle_SM idleSM = Idle_SM(Idle_SM::INI, "Idle");

//timers
ulong update_interval_ms, prev_cycle_ms;

//inputs variables
bool Sgo, Sup, Sdown;
bool buttonArray[3] = {0};

//rising and falling edges aux variables 
bool prev_Sgo = 0, prev_Sup = 0, prev_Sdown = 0;
bool re_Sgo, re_Sup, re_Sdown; 
bool fe_Sgo, fe_Sup, fe_Sdown; 

// Create an instance of NeoPixelConnect and initialize it
// to use GPIO pin 5 as the control pin, for a string
// of 8 neopixels.
uint8_t startupColors[MAXIMUM_NUM_NEOPIXELS][3] = {0}; //colors for startup sequence
NeoPixelConnect strip(NEOPIXEL_PIN, MAXIMUM_NUM_NEOPIXELS, pio0, 0);

void readInputs() 
{
  Sgo = !digitalRead(SGO_PIN);
  Sup = !digitalRead(SUP_PIN);
  Sdown = !digitalRead(SDOWN_PIN);
  buttonArray[0] = Sgo;
  buttonArray[1] = Sup;
  buttonArray[2] = Sdown;
}

void detectEdge() 
{
  re_Sgo = Sgo && !prev_Sgo;
  re_Sup = Sup && !prev_Sup;
  re_Sdown = Sdown && !prev_Sdown;
  fe_Sdown = !Sdown && prev_Sdown;
  fe_Sgo = !Sgo && prev_Sgo;
  fe_Sup = !Sup && prev_Sup;
  prev_Sgo = Sgo;
  prev_Sup = Sup;
  prev_Sdown = Sdown;
}

void updateTimers() 
{
  supFuncSM.updateTimeInState();
  configModeSM.updateTimeInState();
  timerTimeSM.updateTimeInState();
  colorSM.updateTimeInState();
  loopSM.updateTimeInState();
  effectSM.updateTimeInState();
  idleSM.updateTimeInState();
}

void setup() 
{
  //set pin modes
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(SGO_PIN, INPUT_PULLUP);
  pinMode(SUP_PIN, INPUT_PULLUP);
  pinMode(SDOWN_PIN, INPUT_PULLUP);

  // set interval for reading inputs and updating state machines
  cycle_period_ms = CYCLE_PERIOD_MS;
  prev_cycle_ms = millis();

  Serial.begin(115200);
  //ready sequence
  digitalWrite(LED_BUILTIN, HIGH);
  ulong timeNow = millis();
  
  //STARTUP SEQUENCE
  int i = 0;
  while(i < MAXIMUM_NUM_NEOPIXELS) {
    if(millis() - timeNow >= STARTUP_SEQ_MS) {
      //store each RGB value in an array for every LED 
      startupColors[i][0] = 255-(i*255/(MAXIMUM_NUM_NEOPIXELS-1));    
      startupColors[i][1] = i*255/(MAXIMUM_NUM_NEOPIXELS-1);
      startupColors[i][2] = 0;
      strip.neoPixelSetValue(i, startupColors[i][0], startupColors[i][1], startupColors[i][2], true); 
      timeNow = millis();
      i++;
    }
  }
  strip.neoPixelClear(true);  A
}

void loop() 
{
  ulong timestamp = millis();
  if(timestamp - prev_cycle_ms >= cycle_period_ms) {
    prev_cycle_ms = timestamp;

    readInputs();
    detectEdge();
    updateTimers();

    // run SM state transitions:
    supFuncSM.run(&loopSM, &idleSM, re_Sup, fe_Sup);
    configModeSM.run(&supFuncSM, &idleSM);
    timerTimeSM.run(&configModeSM, &loopSM, fe_Sdown);
    colorSM.run(&configModeSM, fe_Sdown);
    effectSM.run(&configModeSM, &loopSM, fe_Sdown);
    loopSM.run(&supFuncSM, &idleSM, fe_Sgo, fe_Sdown);
    idleSM.run(&loopSM, &configModeSM, buttonArray, 3);

    // run SM outputs
    configModeSM.output(&strip);
    timerTimeSM.output(&strip);
    colorSM.output(&strip);
    effectSM.output(&strip);
    loopSM.output(&strip);
    idleSM.output(&strip);
  }  
}  

