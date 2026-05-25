#include "sd_logger.h"
#include <stdio.h>
#include <string.h>
#include "pff.h"
#include "sd.h"
#include "spi.h"

static FATFS fs_global;
static uint8_t sd_ready = 0;

void sd_init(void) {
    sd_ready = 0;
    
    if (disk_initialize() != 0) {
        return;
    }
    
    if (pf_mount(&fs_global) != FR_OK) {
        return;
    }

    if (pf_open("LOG.TXT") == FR_OK) {
        pf_lseek(0); 
        sd_ready = 1;
    }
}

void sd_log_data(uint16_t adc_raw, float alcoolemie_mgL) {
    WORD bytes_written;
    char buffer[64];

    if (!sd_ready) {
        return;
    }

    int parte_int = (int)alcoolemie_mgL;
    int parte_zec = (int)((alcoolemie_mgL - parte_int) * 100);
    sprintf(buffer, "ADC:%u BAC:%d.%02d mg/L\r\n", adc_raw, parte_int, parte_zec);
    UINT len = (UINT)strlen(buffer);

    if (pf_write(buffer, len, &bytes_written) != FR_OK) {
        sd_ready = 0;
        return;
    }

    if (pf_write(0, 0, &bytes_written) != FR_OK) {
        sd_ready = 0;
        return;
    }
}