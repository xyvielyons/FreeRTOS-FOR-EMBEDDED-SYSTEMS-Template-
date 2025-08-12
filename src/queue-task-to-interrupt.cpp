#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "queue.h"
#include "task.h"

#define yellowLed 4
#define greenLed 3
#define redLed 5 

#define interruptPin 2
#define TaskPin 7

volatile bool ledState = false;

// The task toggles TASK_PIN every second
void toggleTask(void *pvParameters) {
  pinMode(TaskPin, OUTPUT);
  while (1) {
    digitalWrite(TaskPin, HIGH);
    vTaskDelay(pdMS_TO_TICKS(500));
    digitalWrite(TaskPin, LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}


void interruptISR(){
  ledState = !ledState;
  digitalWrite(redLed,ledState);
}

void setup(){
  Serial.begin(9600);
  pinMode(redLed,OUTPUT);
  digitalWrite(redLed,LOW);

  attachInterrupt(digitalPinToInterrupt(interruptPin),interruptISR,RISING);

  xTaskCreate(toggleTask,"toggle task",128,NULL,1,NULL);
}

void loop(){

}