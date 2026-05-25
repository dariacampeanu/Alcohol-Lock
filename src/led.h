#ifndef LED_H
#define LED_H
#include <avr/io.h>
void led_init(void);
void led_green_on(void);
void led_green_off(void);
void led_red_on(void);
void led_red_off(void);
#endif