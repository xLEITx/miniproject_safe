#ifndef ENCODER
#define ENCODER
#include <stdint.h>
#include <driver/gpio.h>

uint8_t get_encoder_clicks(void);
void encoder_setup_pcnt();
void encoder_button_setup(gpio_isr_t button_isr);
void encoder_reset_counter();
#endif