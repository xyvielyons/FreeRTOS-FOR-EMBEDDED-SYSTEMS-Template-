#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "semphr.h"

SemaphoreHandle_t countingSemaphore;

void myTask(void *pvParameters) {
  int id = (int)pvParameters;

  while (1) {
    Serial.print("Task ");
    Serial.print(id);
    Serial.println("Waiting for resource..... ");

    xSemaphoreTake(countingSemaphore,portMAX_DELAY);

    Serial.print("Task ");
    Serial.print(id);
    Serial.println("got resource!");

    vTaskDelay(pdMS_TO_TICKS(2000));
    Serial.print("Task ");
    Serial.print(id);
    Serial.println("releasing resource ..");

    xSemaphoreGive(countingSemaphore);
    vTaskDelay(pdMS_TO_TICKS(1000));
  } 
}



void setup() {
  Serial.begin(9600);

  countingSemaphore = xSemaphoreCreateCounting(2,2);

  if (countingSemaphore == NULL) {
    Serial.println("Failed to create counting semaphore");
    while (1);
  }

  for (int i = 1; i <= 3; i++)
  {
    xTaskCreate(myTask,"Task",128,(void *)i,1,NULL);
  }
  
}

void loop() {
  // Nothing here
}
