#include "button.h"
#include <avr/interrupt.h>

volatile uint8_t button_flag = 0;

void button_init(void) {
    DDRD &= ~(1 << BUTTON_PIN);
    PORTD |= (1 << BUTTON_PIN);
    
    EICRA |= (1 << ISC01);
    EIMSK |= (1 << INT0);
}

uint8_t is_button_pressed(void) { 
    return button_flag; 
}

void clear_button_flag(void) { 
    button_flag = 0; 
}

ISR(INT0_vect) { 
    button_flag = 1; 
}