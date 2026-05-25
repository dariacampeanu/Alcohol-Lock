#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdio.h>
#include <math.h>

#include "led.h"
#include "buzzer.h"
#include "servo.h"
#include "adc.h"
#include "lcd_i2c.h"
#include "sd_logger.h"
#include "button.h"
#include "uart.h"

#define RL_VALUE 10.0       
#define R0_CLEAN_AIR 60.0   
#define LIMITA_MGL 0.15     

float calculeaza_alcoolemie(uint16_t adc_raw) {
    if (adc_raw == 0) adc_raw = 1; 
    float v_out = ((float)adc_raw / 1024.0) * 5.0;
    float rs = RL_VALUE * (5.0 - v_out) / v_out;
    float ratio = rs / R0_CLEAN_AIR;
    float mgL = 0.4 * pow(ratio, -1.431);
    if (mgL < 1.00) { mgL = 0.0; }
    return mgL;
}

int main(void) {
    uart_init();
    led_init();
    buzzer_init();
    servo_init();
    adc_init();
    lcd_init();
    sd_init();
    button_init();
    
    sei(); 
    
    servo_lock();
    led_red_off();
    led_green_off();
    buzzer_off();
    
    char alcoolemie_str[16]; 
    
    while(1) {
        lcd_clear();
        lcd_set_cursor(0, 0);
        lcd_print("Apasati butonul");
        lcd_set_cursor(0, 1);
        lcd_print("pentru test...");
        
        clear_button_flag(); 
        while(!is_button_pressed()) {
            _delay_ms(100);
        }
        clear_button_flag(); 
        
        lcd_clear();
        lcd_set_cursor(0, 0);
        lcd_print("Esti gata de");
        lcd_set_cursor(0, 1);
        lcd_print("testare!");
        _delay_ms(2000);
        
        lcd_clear();
        lcd_set_cursor(0, 0);
        lcd_print("Se detecteaza");
        lcd_set_cursor(0, 1);
        lcd_print("date...");
        _delay_ms(3000); 
        
        uint16_t adc_raw = adc_read(0);
        float alcoolemie_mgL = calculeaza_alcoolemie(adc_raw);
        sd_log_data(adc_raw, alcoolemie_mgL);
        int partea_intreaga = (int)alcoolemie_mgL;
        int partea_zecimala = (int)((alcoolemie_mgL - partea_intreaga) * 100); 
        
        sprintf(alcoolemie_str, "BAC:%d.%02d mg/L", partea_intreaga, partea_zecimala);
        
        lcd_clear();
        if (alcoolemie_mgL > LIMITA_MGL) {
            // ----- CAZ ROSU -----
            lcd_set_cursor(0, 0);
            lcd_print("Nu poti conduce!");
            lcd_set_cursor(0, 1);
            lcd_print(alcoolemie_str); 
            
            led_red_on(); 
            servo_lock(); 
            
            for (long i = 0; i < 5000; i++) {
                buzzer_on();
                _delay_us(500); 
                buzzer_off();
                _delay_us(500); 
            }
            
        } else {
            // ----- CAZ VERDE -----
            lcd_set_cursor(0, 0);
            lcd_print("Gata de condus!");
            lcd_set_cursor(0, 1);
            lcd_print(alcoolemie_str); 
            
            led_green_on();   
        
            servo_spin_continuous(); 
        }
        
        _delay_ms(1000); 
        clear_button_flag();
    
        while(!is_button_pressed()) {
            _delay_ms(100); 
        }
        
        clear_button_flag();
    
        servo_lock(); 
        led_red_off();
        led_green_off();
        buzzer_off();
    }
    return 0;
}