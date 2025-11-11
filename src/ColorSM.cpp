#include "ColorSM.h"
#include "ConfigModeSM.h"

Color_SM::Color_SM(int st, const char* SM_name) : stateMachine(st, SM_name) {}

void Color_SM::run(ConfigMode_SM *configModeSM, bool switchPressed)
{

    if(configModeSM->state != configModeSM->COLOR) {
        this->newState = COLOR_INI;
        updateState();
        return;
    }

    switch (state)
    {
        case COLOR_INI:
            if (configModeSM->state == configModeSM->COLOR) {
                this->newState = COLOR_VIOLET;
                color[0] = 255;
                color[1] = 0;
                color[2] = 255;
            }
            break;

        case COLOR_VIOLET:
            if (switchPressed) {
                this->newState = COLOR_BLUE;
                color[0] = 0;
                color[1] = 0;
                color[2] = 255;
            }
            break;

        case COLOR_BLUE:
            if (switchPressed) {
                this->newState = COLOR_CYAN;
                color[0] = 0;
                color[1] = 255;
                color[2] = 255;   
            }  
            break;
        
        case COLOR_CYAN:
            if (switchPressed) {
                this->newState = COLOR_GREEN;
                color[0] = 0;
                color[1] = 255;
                color[2] = 0;   
            }  
            break;
        
        case COLOR_GREEN:
            if (switchPressed) {
                this->newState = COLOR_YELLOW;
                color[0] = 255;
                color[1] = 200;
                color[2] = 0;   
            }  
            break;

        case COLOR_YELLOW:
            if (switchPressed) {
                this->newState = COLOR_ORANGE;
                color[0] = 255;
                color[1] = 70;
                color[2] = 0; 
            }  
            break;

        case COLOR_ORANGE:
            if (switchPressed) {
                this->newState = COLOR_WHITE;
                color[0] = 255;
                color[1] = 255;
                color[2] = 255; 
            }  
            break;
        
        case COLOR_WHITE:
            if (switchPressed) {
                this->newState = COLOR_VIOLET;
                color[0] = 255;
                color[1] = 0;
                color[2] = 255;
            }  
            break;
    }

    memcpy(ledColor, this->color, sizeof(this->color));
    updateState();
}

void Color_SM::output(NeoPixelConnect *strip) const 
{
    if(state != COLOR_INI && state != IDLE)
        strip->neoPixelSetValue(MAXIMUM_NUM_NEOPIXELS - 1, color[0], color[1], color[2], true);
}

void Color_SM::state2string(char* strState) const 
{
  switch (state)
  { 
    case COLOR_INI:
      strcpy(strState, "INI");
      break;
    case COLOR_VIOLET:
      strcpy(strState, "VIOLET");
      break;
    case COLOR_BLUE:
      strcpy(strState, "BLUE");   
      break;
    case COLOR_CYAN:
      strcpy(strState, "CYAN"); 
      break;
    case COLOR_GREEN:
      strcpy(strState, "GREEN"); 
      break;
    case COLOR_YELLOW:
      strcpy(strState, "YELLOW"); 
      break;
    case COLOR_ORANGE:
      strcpy(strState, "ORANGE"); 
      break;
    case COLOR_WHITE:
      strcpy(strState, "WHITE"); 
      break;
  }
}