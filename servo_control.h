#pragma once
#include <ESP32Servo.h>

extern Servo doorServo;

void servoTask(void *pvParameters);