#include "servo.h"

void servo_init(void) {
    DDRB |= (1 << PB1); 
    
    TCCR1A = (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11); 
    ICR1 = 40000; 

    PORTB &= ~(1 << PB1);
}

void servo_lock(void) { 
    TCCR1A &= ~(1 << COM1A1); 
    PORTB &= ~(1 << PB1);     
}

void servo_spin_continuous(void) { 
    TCCR1A |= (1 << COM1A1); 
    
    OCR1A = 4000; 
}