#include "servo_control.h"
#include "config.h"
#include "shared.h"

#define CMD_OPEN 1

void servoTask(void *pvParameters) {
    doorServo.attach(SERVO_PIN);
    doorServo.writeMicroseconds(LOWEST_MICRO);

    int command;

    while (true) {
        if (xQueueReceive(servoQueue, &command, portMAX_DELAY)) {
            if (command == CMD_OPEN) {
                setDoorStatus(true);
                doorServo.writeMicroseconds(HIGHEST_MICRO);
                vTaskDelay(10000 / portTICK_PERIOD_MS);
                doorServo.writeMicroseconds(LOWEST_MICRO);
                int flush;
                while(xQueueReceive(servoQueue, &flush, 0) == pdTRUE) {}
                setDoorStatus(false);
            }
        }
    }
}