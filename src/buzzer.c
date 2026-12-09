#include <stdio.h>
#include "driver/ledc.h"
#include "esp_err.h"
#include "pitches.h"
#include "freertos/FreeRTOS.h"

#define BUZZER_PIN 21
#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_CHANNEL LEDC_CHANNEL_0
#define LEDC_MODE LEDC_LOW_SPEED_MODE
#define LEDC_DUTY_RES   LEDC_TIMER_10_BIT //(0 - 1023)
#define LEDC_DUTY_50    (512)   

void buzzer_setup(){
    ledc_timer_config_t timer_cfg = {
        .speed_mode = LEDC_MODE,
        .duty_resolution = LEDC_DUTY_RES,
        .timer_num = LEDC_TIMER,
        .freq_hz = 1000,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));

    ledc_channel_config_t ledc_channel_cfg = {
        .speed_mode     = LEDC_MODE,
        .channel        = LEDC_CHANNEL,
        .timer_sel      = LEDC_TIMER,
        .intr_type      = LEDC_INTR_DISABLE,
        .gpio_num       = BUZZER_PIN,
        .duty           = 0,                    
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_cfg));


}

void buzzer_play_tone(uint32_t freq_hz, uint32_t duty) {
    if (freq_hz == 0 || duty == 0) {
        // Зупинка звуку
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 0));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));
    } else {
        
        ESP_ERROR_CHECK(ledc_set_freq(LEDC_MODE, LEDC_TIMER, freq_hz));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_MODE, LEDC_CHANNEL));
    }
}

void buzzer_error(void){
    buzzer_play_tone(NOTE_G4, 512);
    vTaskDelay(pdMS_TO_TICKS(500));
    buzzer_play_tone(REST, 512);
    buzzer_play_tone(NOTE_DS4, 512);
    vTaskDelay(pdMS_TO_TICKS(1000));
    buzzer_play_tone(REST, 512);

}

void buzzer_success(void){
    buzzer_play_tone(NOTE_C5, 512);
    vTaskDelay(pdMS_TO_TICKS(500));
    buzzer_play_tone(NOTE_G5, 512);
    vTaskDelay(pdMS_TO_TICKS(500));
    buzzer_play_tone(NOTE_E5, 512);
    vTaskDelay(pdMS_TO_TICKS(500));
    buzzer_play_tone(REST, 512);

}

void buzzer_alarm(void){
    buzzer_play_tone(NOTE_A5, 512);
    vTaskDelay(pdMS_TO_TICKS(180));
    buzzer_play_tone(NOTE_E5, 512);
    vTaskDelay(pdMS_TO_TICKS(180));
}