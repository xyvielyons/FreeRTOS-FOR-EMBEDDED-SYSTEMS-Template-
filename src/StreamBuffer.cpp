#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include "stream_buffer.h"


StreamBufferHandle_t xStreamBuffer;


void senderTask(void *pvParameters){
  const char *data = "Hello StreamBuffer";
  while(1){
    xStreamBufferSend(xStreamBuffer,(void *)data,strlen(data),portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }

}
void receiverTask(void *pvParameters){
  char buffer[20];
  size_t received;
  while(1){
    received = xStreamBufferReceive(xStreamBuffer,buffer,sizeof(buffer),portMAX_DELAY);
    if(received > 0){
      buffer[received] = '\0';
      Serial.println(buffer);

    }
  }
}


void setup(){
  Serial.begin(9600);

  xStreamBuffer = xStreamBufferCreate(100,1);

  if (xStreamBuffer == NULL) {
    Serial.println("Failed to create stream buffer");
    while (1);
  }

  xTaskCreate(senderTask,"Sender",128,NULL,1,NULL);
  xTaskCreate(receiverTask,"Receiver",128,NULL,1,NULL);

}
void loop(){

}