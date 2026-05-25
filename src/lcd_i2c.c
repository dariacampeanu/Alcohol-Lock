#include "lcd_i2c.h"
#include <avr/io.h>
#include <util/delay.h>

#define LCD_ADDR 0x27

void i2c_init_standalone(void) {
    TWSR = 0x00;
    TWBR = 72;
    TWCR = (1 << TWEN);
}

void i2c_start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

void i2c_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

void i2c_write(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

static void lcd_write_byte(uint8_t data) {
    i2c_start();
    i2c_write((LCD_ADDR << 1) | 0);
    i2c_write(data | 0x08);
    i2c_stop();
}

static void lcd_pulse_en(uint8_t data) {
    lcd_write_byte(data | 0x04);
    _delay_us(1);
    lcd_write_byte(data & ~0x04);
    _delay_us(50);
}

static void lcd_write_nibble(uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | rs;
    lcd_write_byte(data);
    lcd_pulse_en(data);
}

static void lcd_cmd(uint8_t cmd) {
    lcd_write_nibble(cmd & 0xF0, 0);
    lcd_write_nibble((cmd << 4) & 0xF0, 0);
}

static void lcd_data(uint8_t data) {
    lcd_write_nibble(data & 0xF0, 0x01);
    lcd_write_nibble((data << 4) & 0xF0, 0x01);
}

void lcd_init(void) {
    i2c_init_standalone(); // Initializam pinii de I2C
    _delay_ms(50);
    
    lcd_write_nibble(0x30, 0); _delay_ms(5);
    lcd_write_nibble(0x30, 0); _delay_us(150);
    lcd_write_nibble(0x30, 0);
    lcd_write_nibble(0x20, 0);
    
    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_clear();
}

void lcd_clear(void) {
    lcd_cmd(0x01);
    _delay_ms(2);
}

void lcd_set_cursor(uint8_t col, uint8_t row) {
    uint8_t offsets[] = {0x00, 0x40};
    if (row > 1) row = 1;
    lcd_cmd(0x80 | (col + offsets[row]));
}

void lcd_print(const char* str) {
    while (*str) {
        lcd_data((uint8_t)(*str));
        str++;
    }
}