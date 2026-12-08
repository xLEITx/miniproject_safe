#include <stdio.h>
#include "encoder.h"
#include "driver/pulse_cnt.h"
#include "driver/gpio.h"
#include "esp_attr.h"


#define ENCODER_A_PIN 7
#define ENCODER_B_PIN 5
#define ENCODER_BUTTON_PIN 4

pcnt_unit_handle_t pcnt_unit = NULL;
pcnt_channel_handle_t pcnt_channel_0 = NULL;
pcnt_channel_handle_t pcnt_channel_1 = NULL;

void IRAM_ATTR button_isr(void *args){

};

void encoder_button_setup(){
    gpio_config_t button_cfg ={
        .mode = GPIO_MODE_INPUT,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .intr_type = GPIO_INTR_NEGEDGE,
        .pin_bit_mask = (1ULL << ENCODER_BUTTON_PIN)
    };
    gpio_config(&button_cfg);
    gpio_install_isr_service(0);
    gpio_isr_handler_add(ENCODER_BUTTON_PIN, button_isr, NULL);
};

void encoder_setup_pcnt(){
    pcnt_unit_config_t unit_cfg = {
        .high_limit = 40,
        .low_limit = -4,
        .flags = {
            .accum_count = false
        }
        
    };
    ESP_ERROR_CHECK(pcnt_new_unit(&unit_cfg, &pcnt_unit));

    pcnt_chan_config_t chan_cfg_0 = {
        .edge_gpio_num = ENCODER_A_PIN,
        .level_gpio_num = ENCODER_B_PIN
    };
    ESP_ERROR_CHECK(pcnt_new_channel(pcnt_unit, &chan_cfg_0, &pcnt_channel_0));

    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(
        pcnt_channel_0,
        PCNT_CHANNEL_EDGE_ACTION_INCREASE,
        PCNT_CHANNEL_EDGE_ACTION_DECREASE)
    );

    ESP_ERROR_CHECK(pcnt_channel_set_level_action(
        pcnt_channel_0,
        PCNT_CHANNEL_LEVEL_ACTION_KEEP,
        PCNT_CHANNEL_LEVEL_ACTION_INVERSE
    ));
    
     pcnt_chan_config_t chan_cfg_1 = {
        .edge_gpio_num = ENCODER_B_PIN,
        .level_gpio_num = ENCODER_A_PIN
    };

    ESP_ERROR_CHECK(pcnt_new_channel(pcnt_unit, &chan_cfg_1, &pcnt_channel_1));
    
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(
        pcnt_channel_1,
        PCNT_CHANNEL_EDGE_ACTION_DECREASE,
        PCNT_CHANNEL_EDGE_ACTION_INCREASE)
    );

    ESP_ERROR_CHECK(pcnt_channel_set_level_action(
        pcnt_channel_0,
        PCNT_CHANNEL_LEVEL_ACTION_KEEP,
        PCNT_CHANNEL_LEVEL_ACTION_INVERSE
    ));
    

    pcnt_glitch_filter_config_t filter_config = {
        .max_glitch_ns = 1000,
    };
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(pcnt_unit, &filter_config));

    ESP_ERROR_CHECK(pcnt_unit_enable(pcnt_unit));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(pcnt_unit));
    ESP_ERROR_CHECK(pcnt_unit_start(pcnt_unit));

}

uint8_t get_encoder_clicks(void){
    int pulse_count = 0;
    pcnt_unit_get_count(pcnt_unit, &pulse_count);
    return (uint8_t)(pulse_count/4);
}

void encoder_reset_counter(){
    pcnt_unit_clear_count(pcnt_unit);
};