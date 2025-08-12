#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "semphr.h"

SemaphoreHandle_t binarySemaphore;

void Task1(void *pvParameters) {
  while (1) {
    // Do some work here
    Serial.println("Task1: Work done, giving semaphore.");
    xSemaphoreGive(binarySemaphore);  // Signal Task2

    vTaskDelay(pdMS_TO_TICKS(2000));  // Repeat every 2 seconds
  }
}

void Task2(void *pvParameters) {
  while (1) {
    Serial.println("Task2: Waiting for semaphore...");
    if (xSemaphoreTake(binarySemaphore, portMAX_DELAY) == pdTRUE) {
      Serial.println("Task2: Semaphore taken! Doing work now.");
      // Do some work after being signaled
    }
  }
}

void setup() {
  Serial.begin(9600);

  binarySemaphore = xSemaphoreCreateBinary();

  if (binarySemaphore == NULL) {
    Serial.println("Failed to create binary semaphore");
    while (1);
  }

  xTaskCreate(Task1, "Task1", 128, NULL, 1, NULL);
  xTaskCreate(Task2, "Task2", 128, NULL, 1, NULL);
}

void loop() {
  // Nothing here
}
