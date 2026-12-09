#ifndef BUZZER
#define BUZZER
#include <stdio.h>
void buzzer_setup();
void buzzer_play_tone(uint32_t freq_hz, uint32_t duty);
void buzzer_error(void);
void buzzer_success(void);
void buzzer_alarm(void);

#endif