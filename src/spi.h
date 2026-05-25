#ifndef SPI_H
#define SPI_H
#include <stdint.h>
#include <avr/io.h>

void SPI_init(void);
uint8_t SPI_exchange(uint8_t data);

#endif