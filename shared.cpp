#include "shared.h"

QueueHandle_t servoQueue;
SemaphoreHandle_t doorMutex;
volatile bool doorIsOpen = false;

void setDoorStatus(bool state) {
  xSemaphoreTake(doorMutex, portMAX_DELAY);
  doorIsOpen = state;
  xSemaphoreGive(doorMutex);
}

bool getDoorStatus() {
  bool temp;
  xSemaphoreTake(doorMutex, portMAX_DELAY);
  temp = doorIsOpen;
  xSemaphoreGive(doorMutex);
  return temp;
}