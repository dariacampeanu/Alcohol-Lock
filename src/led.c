#include "led.h"
void led_init(void) {
    DDRD |= (1 << PD6) | (1 << PD7);
    led_green_off();
    led_red_off();
}
void led_green_on(void) { PORTD |= (1 << PD6); }
void led_green_off(void) { PORTD &= ~(1 << PD6); }
void led_red_on(void) { PORTD |= (1 << PD7); }
void led_red_off(void) { PORTD &= ~(1 << PD7); }