#include "encoder.h"
#include "pitches.h"
#include "buzzer.h"
#include "servo.h"
#include "esp_task.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "driver/ledc.h"

const char *ENC_TAG = "Encoder";

void app_main() {
    encoder_setup_pcnt();
    buzzer_setup();
    servo_setup();

    while(1){
        ESP_LOGI(ENC_TAG, "Encoder position: %d", get_encoder_clicks());
        servo_close();
        vTaskDelay(pdMS_TO_TICKS(2000));
        servo_open();
        vTaskDelay(pdMS_TO_TICKS(2000));
    }

}