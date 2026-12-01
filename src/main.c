#include <stdlib.h>
#include <inttypes.h>

#include "pot.h"
#include "servo.h"
#include "logger.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define SERVO_PIN 18

Pot pot = {
    .unit = ADC_UNIT_1,
    .channel = ADC_CHANNEL_0,
    .atten = ADC_ATTEN_DB_12,
    .outMinVal = POT_IN_MIN,
    .outMaxVal = POT_ANGLE_MAX
};

Servo servo = {
    .pin = SERVO_PIN,
    .timer = LEDC_TIMER_0,
    .channel = LEDC_CHANNEL_0,
};

Logger logger = {
    .tag = "servo homework:"
};

int32_t lastPotAngle = 0;

static void handleAngle(int32_t angle) {
    logInfo(&logger, "pot angle: %" PRId32, angle);
    if (angle > SERVO_MAX_ANGLE) {
        logWarning(&logger, "deviation: %" PRId32, angle - SERVO_MAX_ANGLE);
    }
    setServoAngle(&servo, angle);
    lastPotAngle = angle;
}

void app_main() {
    initPot(&pot);
    initServo(&servo);

    setServoAngle(&servo, 0); // reset servo to 0
    vTaskDelay(pdMS_TO_TICKS(1000));
    handleAngle(readPot(&pot));
    vTaskDelay(pdMS_TO_TICKS(1000));

    while(1) {
        int32_t potAngle = readPot(&pot);
        if (abs(potAngle - lastPotAngle) >= 2) {
            handleAngle(potAngle);
        }
        vTaskDelay(pdMS_TO_TICKS(PERIOD_US / 1000));
    }
}