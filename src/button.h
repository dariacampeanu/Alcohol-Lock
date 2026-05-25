#ifndef BUTTON_H
#define BUTTON_H
#include <avr/io.h>
#define BUTTON_PIN PD2
void button_init(void);
uint8_t is_button_pressed(void);
void clear_button_flag(void);
#endif