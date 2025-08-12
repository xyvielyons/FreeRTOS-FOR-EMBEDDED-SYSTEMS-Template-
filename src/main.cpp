#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "timers.h"

#define Auto_Reload_PERIOD 500

TimerHandle_t xTimer;

void oneShotTimerCallback(TimerHandle_t xTimer){
  Serial.println("Auto reload callback executed");

}

void setup(){
  Serial.begin(9600);

  xTimer = xTimerCreate(
    "Auto reload timer",
    pdMS_TO_TICKS(Auto_Reload_PERIOD),
    pdTRUE,
    NULL,
    oneShotTimerCallback
  );

  xTimerStart(xTimer,0);
}

void loop(){

}