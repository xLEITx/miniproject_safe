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

#define BUTTON_PIN 18

const char *ENC_TAG = "Encoder";
const char *CODE_TAG = "Code";
const char *STATUS_TAG = "Status";

uint8_t code[4] = {0};
uint8_t unlock_code[4] = {4,5,2,9};
bool is_locked = true;
bool is_code_set = false;

const uint8_t tries = 3;
uint8_t current_try = 1;

volatile uint8_t current_position = 0;
volatile bool is_position_changed = false;

uint8_t correct_numbers_count = 0;

volatile uint64_t last_interrupt_encoder = 0;
volatile uint64_t last_interrupt_button = 0;

volatile bool is_button_pressed = false;

void IRAM_ATTR button_isr(void *args){
    uint64_t now = esp_timer_get_time();
    if (now - last_interrupt_button > 200000ULL)
    {
        last_interrupt_button = now;
        is_button_pressed = true;
    }
}

void IRAM_ATTR encoder_button_isr(void *arg){
    uint64_t now = esp_timer_get_time();
    if (now - last_interrupt_encoder > 200000ULL)
    {
        current_position++;
        last_interrupt_encoder = now;
        is_position_changed = true;
    }
    
}

void button_setup(void){
    gpio_config_t button_cfg ={
        .pin_bit_mask = (1ULL<<BUTTON_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE
    };
    gpio_config(&button_cfg);
    gpio_install_isr_service(0);
    gpio_isr_handler_add(BUTTON_PIN, button_isr, NULL);

}

void show_current_state(void){
    ESP_LOGI(CODE_TAG, " %d %d %d %d", code[0], code[1], code[2], code[3]);
    vTaskDelay(pdMS_TO_TICKS(200));
}

void code_input(void){
    if (current_position < 4)
    {
       code[current_position] = get_encoder_clicks();
    }
    
}

void unlock(void){
    ESP_LOGW(CODE_TAG, "UNLOCKED");
    current_position = 0;
    current_try = 1;
    is_locked = false;
    encoder_reset_counter();
    servo_open();
    buzzer_success();
}

void lock(void){
    servo_close();
    current_position = 0;
    current_try = 1;
    is_locked = true;
    for (size_t i = 0; i < 4; i++)
    {
        code[i] = 0;
    }
    encoder_reset_counter();
    buzzer_success();
    

}

void block(void){
    static bool announced = false;
    if (!announced) {
        ESP_LOGE(CODE_TAG, "LOCKED! Too many wrong attempts. Reboot required.");
        servo_close();
        announced = true;
    }
    buzzer_alarm();
    vTaskDelay(pdMS_TO_TICKS(500));
}

void next_try(void){
    correct_numbers_count = 0;
    current_try++;
    current_position = 0;
    for (size_t i = 0; i < 4; i++)
    {
        code[i] = 0;
    }
                    
    encoder_reset_counter();
    buzzer_error();
}



void app_main() {
    button_setup();
    encoder_setup_pcnt();
    buzzer_setup();
    servo_setup();
    servo_close();
    encoder_button_setup(encoder_button_isr);

    while(1){

        if (is_button_pressed && is_code_set)
        {   
            is_button_pressed = false;
            if (is_locked)
            {
                next_try();
            }else{
                lock();
            }

           
            
        }
        

        if (is_position_changed)
        {   
            is_position_changed = false;
            encoder_reset_counter();  
        }
        
        if (is_locked)
        {
            if (current_try == (tries+1))
            {
                block();
            }else{
                code_input();
                show_current_state();

                if (current_position == 4 && is_code_set)
                {
                    correct_numbers_count = 0;
                    for (size_t i = 0; i < 4; i++)
                    {
                        if (code[i] == unlock_code[i])
                        {
                            correct_numbers_count++;
                        }
                        
                    }

                    if (correct_numbers_count == 4)
                    {
                        unlock();
                    }else{
                        next_try();
                    }
                        
                }else if (current_position == 4 && !is_code_set)
                {
                    for (size_t i = 0; i < 4; i++)
                    {
                        unlock_code[i] = code[i];
                        code[i] = 0;
                    }
                    is_code_set = true;
                    current_position = 0;
                    is_position_changed = false;
                    is_button_pressed = false;
                    encoder_reset_counter();
                    ESP_LOGI(STATUS_TAG, "Code has been set");
                    buzzer_success();
                    
                }
                
            }
        }

        vTaskDelay(pdMS_TO_TICKS(20));
        

    }
}