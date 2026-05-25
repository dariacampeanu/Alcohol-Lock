#ifndef SERVO_H
#define SERVO_H
#include <avr/io.h>

void servo_init(void);
void servo_lock(void);
void servo_spin_continuous(void);

#endif