#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "semphr.h"

SemaphoreHandle_t serialMutex;

void task1(void *pvParameters){
  while(1){
    if(xSemaphoreTake(serialMutex,portMAX_DELAY) == pdTRUE){
      Serial.println("Task 1: printing safely");
      vTaskDelay(pdMS_TO_TICKS(500));
      xSemaphoreGive(serialMutex);
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }

}
void task2(void *pvParameters){
  while(1){
    if(xSemaphoreTake(serialMutex,portMAX_DELAY) == pdTRUE){
      Serial.println("Task 2: printing safely");
      vTaskDelay(pdMS_TO_TICKS(500));
      xSemaphoreGive(serialMutex);
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }
}


void setup(){
  Serial.begin(9600);

  serialMutex = xSemaphoreCreateMutex();

  if (serialMutex == NULL) {
    Serial.println("Failed to create mutex");
    while (1);
  }

  xTaskCreate(task1,"Task1",128,NULL,1,NULL);
  xTaskCreate(task2,"Task1",128,NULL,1,NULL);


}
void loop(){

}