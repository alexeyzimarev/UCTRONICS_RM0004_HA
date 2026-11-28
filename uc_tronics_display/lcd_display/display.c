/******
Demo for ssd1306 i2c driver for  Raspberry Pi 
******/
#include <stdio.h>
#include "st7735.h"
#include "time.h"
#include <unistd.h>

int main(void) 
{
	uint8_t symbol = 0;
	
	if(lcd_begin())      //LCD Screen initialization
	{
		fprintf(stderr, "Could not open the LCD on /dev/i2c-1\n");
		return 1;
	}
	printf("LCD initialised, cycling CPU / RAM / temperature / disk\n");
	fflush(stdout);
	sleep(1);
	while(1)
	{
		lcd_display(symbol);
		sleep(1);
        sleep(1);
		symbol++;
		if(symbol==4)
        {
          symbol=0;
        }
	}
	return 0;
}
