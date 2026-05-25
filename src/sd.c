#include <avr/io.h>
#include "sd.h"
#include "spi.h"

static void SD_init() {
	SPI_init();

	SD_DDR |= (1 << SD_SS);
	SD_PORT |= (1 << SD_SS);

    __builtin_avr_delay_cycles(80000);
}

static uint8_t SD_receive() {
	return SPI_exchange(0xFF);
}

static void SD_transmit(uint8_t data){
	SPI_exchange(data);
}

static void SD_release()
{
	SD_DESELECT();
	SD_receive();
}

static BYTE send_command(BYTE cmd, DWORD arg)
{
	BYTE n, res;

	if (cmd & 0x80) {	
		cmd &= 0x7F;
		res = send_command(CMD55, 0);
		if (res > 1) return res;
	}

	SD_DESELECT();
	SD_receive();
	SD_SELECT();
	SD_receive();

	SD_transmit(cmd);				
	SD_transmit((BYTE)(arg >> 24));		
	SD_transmit((BYTE)(arg >> 16));		
	SD_transmit((BYTE)(arg >> 8));		
	SD_transmit((BYTE)arg);			
	n = 0x01;					
	if (cmd == CMD0) n = 0x95;			
	if (cmd == CMD8) n = 0x87;			
	SD_transmit(n);

	n = 10;						
	do {
		res = SD_receive();
	} while ((res & 0x80) && --n);

	return res;					
}

static BYTE CardType;
DSTATUS disk_initialize(void)
{
	BYTE n, cmd, ty, ocr[4];
	WORD tmr;

	SD_DESELECT();	 
	SD_DELAY();
	SD_init();

	if(SD_SELECTED()) 
		disk_writep(0, 0);		
	for(n = 100; n; --n) {
		SD_receive();			
	}

	ty = 0;
	if(send_command(CMD0, 0) == 1) 
	{
		if(send_command(CMD8, 0x1AA) == 1)
		{	
			for(n = 0; n < 4; ++n) 
				ocr[n] = SD_receive();		
			
			if(ocr[2] == 0x01 && ocr[3] == 0xAA) 
			{	
				for(tmr = 12000; tmr && send_command(ACMD41, 1UL << 30); tmr--);	
				
				if(tmr && send_command(CMD58, 0) == 0) 
				{		
					for(n = 0; n < 4; n++) 
						ocr[n] = SD_receive();
					
					ty = (ocr[0] & 0x40)? CT_SD2 | CT_BLOCK: CT_SD2;	
				}
			}
		} else {							
			if(send_command(ACMD41, 0) <= 1) 	
			{
				ty = CT_SD1; cmd = ACMD41;	
			} else {
				ty = CT_MMC; cmd = CMD1;	
			}

			for(tmr = 25000; tmr && send_command(cmd, 0); tmr--);	

			if(!tmr || send_command(CMD16, 512) != 0)			
				ty = 0;
		}
	}

	CardType = ty;
	SD_release();

	if (ty) {
		SPCR &= ~(1 << SPR0);
        SPSR |= (1 << SPI2X);
	}

	return ty? 0: STA_NOINIT;
}

DRESULT disk_readp(BYTE *buf, DWORD lba, WORD offset, WORD cnt)
{
	DRESULT res;
	BYTE rc;
	WORD bc;

	if(!(CardType & CT_BLOCK)) lba *= 512;		

	res = RES_ERROR;
	if(send_command(CMD17, lba) == 0) 
	{		
		bc = 30000;
		do 
		{							
			rc = SD_receive();
		} while(rc == 0xFF && --bc);

		if(rc == 0xFE) 
		{				
			bc = 514 - offset - cnt;

			if(offset) 
			{
				do 
					SD_receive(); 
				while(--offset);
			}

			if(buf) 
			{	
				do
					*buf++ = SD_receive();
				while(--cnt);
			} 
			
			do 
				SD_receive(); 
			while(--bc);

			res = RES_OK;
		}
	}

	SD_release();
	return res;
}

DRESULT disk_writep(const BYTE *buf, DWORD sa)
{
    DRESULT res;
    WORD bc;
    static WORD wc;

    res = RES_ERROR;

    if(buf) 
    {       
        bc = (WORD)sa;
        while(bc && wc) 
        {       
            SD_transmit(*buf++);
            wc--; 
            bc--;
        }
        res = RES_OK;
    } else {
        if(sa) 	
        {   
            if(!(CardType & CT_BLOCK)) sa *= 512;   
            if(send_command(CMD24, (DWORD)sa) == 0) {           
                SD_transmit(0xFF); SD_transmit(0xFE);       
                wc = 512;                                   
                res = RES_OK;
            }
        } else {    

			while(wc > 0) {
                SD_transmit(' '); 
                wc--;
            }

			SD_transmit(0);
            SD_transmit(0);

			if((SD_receive() & 0x1F) == 0x05) 
            {   
                for(bc = 65000; SD_receive() != 0xFF && bc; bc--);  

                if(bc) 
                    res = RES_OK;
            }
            SD_release();
        }
    }

    return res;
}