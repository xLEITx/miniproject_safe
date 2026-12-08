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
const char *CODE_TAG = "Code";
uint8_t code[4] = {0};
uint8_t unlock_code[4] = {4,5,2,9};
const uint8_t tries = 3;
uint8_t current_try = 1;
volatile uint8_t current_position = 0;

volatile uint64_t last_interrupt = 0;

void show_current_state(void){
    ESP_LOGI(CODE_TAG, " %d %d %d %d", code[0], code[1], code[2], code[3]);
    vTaskDelay(pdMS_TO_TICKS(200));
}

void IRAM_ATTR encoder_button_isr(void *arg){
    uint64_t now = esp_timer_get_time();
    if (now - last_interrupt > 20000ULL)
    {
        current_position++;
        last_interrupt = now;
    }
    
}

void code_input(void){
    code[current_position] = get_encoder_clicks();
}

void unlock(void){

}

void block(void){

}



void app_main() {
    encoder_setup_pcnt();
    buzzer_setup();
    servo_setup();
    encoder_button_setup(encoder_button_isr);

    while(1){
       // ESP_LOGI(ENC_TAG, "Encoder position: %d", get_encoder_clicks());
        code_input();
        show_current_state();

        if (current_position == 4)
        {

            
        }
        

    }

}