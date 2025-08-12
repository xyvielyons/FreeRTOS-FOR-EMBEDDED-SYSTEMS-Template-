#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "queue.h"

QueueHandle_t dataQueue;

void vSenderTask(void *pvParameters) {
  int value = 300;
  while (1) {
    xQueueSend(dataQueue, &value, portMAX_DELAY);
    value++;
    vTaskDelay(pdMS_TO_TICKS(10)); // e.g., send every 10 ms
  }
}

void vReceiverTask(void *pvParameters){
  int ReceivedValue;
  TickType_t xLastWakeTime = xTaskGetTickCount();

  while(1){
    xQueueReceive(dataQueue,&ReceivedValue,portMAX_DELAY);
    Serial.print("Received value: ");
    Serial.println(ReceivedValue);
    vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1)); // Wait for next cycle

  }

}

void setup(){
  Serial.begin(9600);

  dataQueue = xQueueCreate(5,sizeof(int));
  if (dataQueue == NULL) {
    Serial.println("Queue creation failed!");
    while(1); // halt here
  }
  xTaskCreate(vSenderTask,"Sender task",256,NULL,1,NULL);
  xTaskCreate(vReceiverTask,"Receiver task",256,NULL,1,NULL);
}

void loop(){}