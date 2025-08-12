#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "event_groups.h"

EventGroupHandle_t eventGroup;
#define BIT_0 (1 << 0)
#define BIT_1 (1 << 1)


void taskA(void *pvParameters){
  while(1){
    Serial.println("TaskA: setting BIT_0");
    xEventGroupSetBits(eventGroup,BIT_0);
    vTaskDelay(pdMS_TO_TICKS(3000));
  }

}
void taskB(void *pvParameters){
  while(1){
    Serial.println("TaskB: setting BIT_1");
    xEventGroupSetBits(eventGroup,BIT_1);
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}
void taskWaiter(void *pvParameters){
  while(1){
    Serial.println("Waiter waiting for BIT_0 and BIT_1");
    EventBits_t bits = xEventGroupWaitBits(
      eventGroup,
      BIT_0 | BIT_1,
      pdTRUE, //clear all bits
      pdTRUE,
      portMAX_DELAY
    );
    Serial.println("Waiter: both bits received running task!");
  }
}


void setup(){
  Serial.begin(9600);

  eventGroup = xEventGroupCreate();

  if (eventGroup == NULL) {
    Serial.println("Failed to create event group");
    while (1);
  }

  xTaskCreate(taskA,"TaskA",128,NULL,1,NULL);
  xTaskCreate(taskB,"TaskB",128,NULL,1,NULL);
  xTaskCreate(taskWaiter,"Task Waiter",128,NULL,1,NULL);


}
void loop(){

}