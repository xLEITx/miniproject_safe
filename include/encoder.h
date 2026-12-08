#ifndef ENCODER
#define ENCODER
#include <stdint.h>

uint8_t get_encoder_clicks(void);
void encoder_setup_pcnt();
void encoder_reset_counter();
#endif