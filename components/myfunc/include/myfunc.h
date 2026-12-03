#ifndef MYFUNC_H
#define MYFUNC_H

#include "esp_attr.h"
#include "esp_log.h"
#include <stdint.h>
void LED_OFF();
void timer_set_period(uint32_t period);
void program_state(volatile bool *standby, volatile bool *reset, volatile bool *running, uint32_t btn1_count, uint32_t btn2_count);
void led_rgb(uint32_t *count_1, uint32_t *count_2, volatile bool *write_led1, volatile bool *write_led2);

#endif