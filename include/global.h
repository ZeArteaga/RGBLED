#ifndef GLOBAL_H
#define GLOBAL_H

#include <Arduino.h>
#define MAXIMUM_NUM_NEOPIXELS 5
#define NEOPIXEL_PIN 6
#include <NeoPixelConnect.h>

#define BUFFER_SIZE 50
#define STARTUP_SEQ_MS 500 //ms
#define DEFAULT_TURNOFF_TIME_MS 2000
#define DEFAULT_BLINK_INTERVAL_MS 250
#define CYCLE_PERIOD_MS 10

extern uint8_t ledColor[3];

// inputs
#define SGO_PIN 2
#define SUP_PIN 3
#define SDOWN_PIN 4

#endif