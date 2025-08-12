#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "message_buffer.h"


MessageBufferHandle_t xMessageBuffer;


void senderTask(void *pvParameters){
  const char *msg1 = "short msg";
  const char *msg2 = "A longer message than the first one ";

  while(1){
    xMessageBufferSend(xMessageBuffer,msg1,strlen(msg1),portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(500));
    xMessageBufferSend(xMessageBuffer,msg2,strlen(msg2),portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(1500));
  }

}
void receiverTask(void *pvParameters){
  char buffer[50];
  size_t received;
  while(1){
    received = xMessageBufferReceive(xMessageBuffer,buffer,sizeof(buffer),portMAX_DELAY);
    if(received > 0){
      buffer[received] = '\0';
      Serial.println(buffer);

    }
  }
}


void setup(){
  Serial.begin(9600);

  xMessageBuffer = xMessageBufferCreate(100);

  if (xMessageBuffer == NULL) {
    Serial.println("Failed to create message buffer");
    while (1);
  }

  xTaskCreate(senderTask,"Sender",128,NULL,1,NULL);
  xTaskCreate(receiverTask,"Receiver",128,NULL,1,NULL);

}
void loop(){

}