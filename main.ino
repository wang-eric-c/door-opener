#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESP32Servo.h>
#include "wifi_ap.h"
#include "servo_control.h"
#include "config.h"
#include "shared.h"

WebServer server(HTTP_PORT);
DNSServer dnsServer;
Servo doorServo;

void setup() {
  doorMutex = xSemaphoreCreateMutex();
  servoQueue = xQueueCreate(5, sizeof(int));

  xTaskCreate(networkTask, "NetworkTask", 4096, nullptr, 1, nullptr);
  xTaskCreate(dnsTask, "DNSTask", 4096, nullptr, 1, nullptr);
  xTaskCreate(servoTask, "ServoTask", 4096, nullptr, 1, nullptr);

}

void loop() {
  //Free RTOS, no loop needed
}
