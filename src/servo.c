#include <stdio.h>
#include "driver/ledc.h"
#include "esp_timer.h"

#define SERVO_PIN 8
#define LEDC_CHANNEL LEDC_CHANNEL_1
#define LEDC_TIMER LEDC_TIMER_1
#define FREQ 50
#define RESOLUTION LEDC_TIMER_12_BIT
#define CLOSED_DUTY 103  // 0 градусів
#define OPEN_DUTY 307  // 180 градусів
#define PERIOD_US 20000     // 50 Гц = 20 мс період

void servo_setup(void){
    ledc_timer_config_t timer_cfg = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = RESOLUTION,
        .freq_hz = FREQ,
        .timer_num = LEDC_TIMER,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));

    ledc_channel_config_t channel_cfg ={
        .channel = LEDC_CHANNEL,
        .duty = CLOSED_DUTY,
        .gpio_num = SERVO_PIN,
        .hpoint = 0,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LEDC_TIMER,
        .flags = {.output_invert = 0}
    };
    ESP_ERROR_CHECK(ledc_channel_config(&channel_cfg));
}

void servo_open(void){
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL, OPEN_DUTY);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL);
}

void servo_close(void){
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL, CLOSED_DUTY);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL);
}