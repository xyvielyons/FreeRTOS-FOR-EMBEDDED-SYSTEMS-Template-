#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "semphr.h"
#include "task.h"


#define yellowLed 4
#define greenLed 3
#define redLed 5 

#define buttonPin 2

SemaphoreHandle_t buttonSemaphore;

void buttonISR(){
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  xSemaphoreGiveFromISR(buttonSemaphore,&xHigherPriorityTaskWoken);
  if (xHigherPriorityTaskWoken) {
    portYIELD_FROM_ISR();
  }
}

void buttonTask(void *pvParameters){
  pinMode(yellowLed,OUTPUT);
  while(1){
    if(xSemaphoreTake(buttonSemaphore,portMAX_DELAY) == pdTRUE){
      digitalWrite(yellowLed,!digitalRead(yellowLed));
      Serial.println("Button pressed! LED toggled");

    }
  }
}
void setup(){
  Serial.begin(9600);
  pinMode(buttonPin,INPUT_PULLUP);

  buttonSemaphore = xSemaphoreCreateBinary();
  if(buttonSemaphore == NULL){
    Serial.println("Failed to create semaphore");
    while (1);
  }

  attachInterrupt(digitalPinToInterrupt(buttonPin),buttonISR,FALLING);
  xTaskCreate(buttonTask,"Button Task",128,NULL,1,NULL);
}

void loop(){

}