#pragma once
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include <freertos/semphr.h>

extern QueueHandle_t servoQueue;
extern SemaphoreHandle_t doorMutex;
extern volatile bool doorIsOpen;

void setDoorStatus(bool state);
bool getDoorStatus();