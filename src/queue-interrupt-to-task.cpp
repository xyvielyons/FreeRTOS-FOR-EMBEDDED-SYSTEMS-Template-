#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "queue.h"
#include "task.h"

#define yellowLed 2
#define greenLed 3
#define redLed 5 
#define button 2

QueueHandle_t buttonQueue;
volatile int pressCount = 0;

void buttonISR() {
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  int localCount = pressCount++;

  xQueueSendFromISR(buttonQueue, &localCount, &xHigherPriorityTaskWoken);
   if (xHigherPriorityTaskWoken) {
    portYIELD_FROM_ISR();
  }
}

void vButtonTask(void *pvParameters){
  int ReceivedCount = 0;
  pinMode(greenLed,OUTPUT);
  digitalWrite(greenLed,LOW);


  while(1){
    if(xQueueReceive(buttonQueue,&ReceivedCount,portMAX_DELAY) == pdTRUE){
      Serial.print("button pressed count: ");
      Serial.println(ReceivedCount);

      if(ReceivedCount % 5 == 0){
        digitalWrite(greenLed,!digitalRead(greenLed));
      }

    }
  }
}

void setup(){
  Serial.begin(9600);
  pinMode(button,INPUT_PULLUP);

  buttonQueue = xQueueCreate(10,sizeof(int));

  if(buttonQueue == NULL){
    Serial.println("Queue creation failed");
    while (1);
  }

  attachInterrupt(digitalPinToInterrupt(button),buttonISR,FALLING);

  xTaskCreate(vButtonTask,"Button Task",256,NULL,1,NULL);
}

void loop(){

}