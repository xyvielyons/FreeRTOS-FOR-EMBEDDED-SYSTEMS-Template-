#include <Arduino.h>
#include <Arduino_FreeRTOS.h>

#define yellowLed 2
#define greenLed 3
#define redLed 5

typedef int TaskProfiler;
TaskProfiler yellowLedProfiler;
TaskProfiler greenLedProfiler;
TaskProfiler redLedProfiler;

void yellowLedTask(void *pvParameters);
void greenLedTask(void *pvParameters);
void redLedTask(void *pvParameters);
bool yellowDeleted = false;

TaskHandle_t  yellowHandle, greenHandle, redHandle;

void setup() {
  Serial.begin(9600);
  xTaskCreate(yellowLedTask,"yellow led task",128,NULL,1, &yellowHandle);
  xTaskCreate(greenLedTask,"green led task",128,NULL,1, &greenHandle);
  xTaskCreate(redLedTask,"red led task",128,NULL,1, &redHandle);
}

void loop() {
  //UBaseType_t freeStack = uxTaskGetStackHighWaterMark(NULL); // NULL = current task
    // Serial.print("Free stack words left: ");
    // Serial.println(freeStack);
}


void yellowLedTask(void *pvParameters){
  pinMode(yellowLed,OUTPUT);
  TickType_t xLastWakeTime = xTaskGetTickCount();

  while(1){
    yellowLedProfiler++;
    Serial.print("yellowLedProfiler: ");
    Serial.println(yellowLedProfiler);
    digitalWrite(yellowLed,digitalRead(yellowLed) ^ 1);
    vTaskDelayUntil(&xLastWakeTime,pdMS_TO_TICKS(300));
  }
}

void redLedTask(void *pvParameters){
  pinMode(redLed,OUTPUT);
  
  TickType_t xLastWakeTime = xTaskGetTickCount();
  while(1){
    redLedProfiler++;
    Serial.print("redLedProfiler: ");
    Serial.println(redLedProfiler);
    digitalWrite(redLed,digitalRead(redLed) ^ 1);
    vTaskDelayUntil(&xLastWakeTime,pdMS_TO_TICKS(300));
    if(greenLedProfiler == 80){
      vTaskSuspend(redHandle);
    }
   
    
  }
}

void greenLedTask(void *pvParameters){
   TickType_t xLastWakeTime = xTaskGetTickCount();


  pinMode(greenLed,OUTPUT);
  while(1){
    greenLedProfiler++;
    Serial.print("greenLedProfiler: ");
    Serial.println(greenLedProfiler);
    digitalWrite(greenLed,digitalRead(greenLed) ^ 1);
    if(!yellowDeleted && yellowLedProfiler >= 10){
      Serial.println("deleted yellow LED task...");
      vTaskDelete(yellowHandle);
      yellowDeleted=true;
    }
   
    vTaskDelayUntil(&xLastWakeTime,pdMS_TO_TICKS(300));

  }
}