#pragma once
#include <WebServer.h>
#include <DNSServer.h>

extern WebServer server;
extern DNSServer dnsServer;

void networkTask(void *pvParamaters);
void dnsTask(void *pvParameters);
void handleRoot();