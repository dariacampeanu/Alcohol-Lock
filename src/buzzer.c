#include "buzzer.h"
void buzzer_init(void) {
    DDRB |= (1 << PB0);
    buzzer_off();
}
void buzzer_on(void) { PORTB |= (1 << PB0); }
void buzzer_off(void) { PORTB &= ~(1 << PB0); }