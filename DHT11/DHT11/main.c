/*
 * DHT11.c
 *
 * Created: 12/16/2025 5:51:57 PM
 * Author : PC
 */ 

#define F_CPU 8000000UL

#include <avr/io.h>
#include <string.h>
#include <stdlib.h>

#include "lcd.h"
#include "sensor.h"




uint8_t I_RH, D_RH, I_Temp, D_Temp, c=0, Checksum;



int main(void)
{
	
	//char data[5];
	
	LCD_Init();
	LCD_Clear();
	LCD_String_xy(0, 0, "Humi =");
	LCD_String_xy(1, 0, "Temp =");
    /* Replace with your application code */
    while (1) 
    {
		Request();
		Response();
		I_RH = Receive_data();
		D_RH = Receive_data();
		I_Temp = Receive_data();
		D_Temp = Receive_data();
		Checksum = Receive_data();
		
		if ((I_RH + D_RH + I_Temp + D_Temp) != Checksum)
		{
			LCD_Clear();
			LCD_String_xy(0, 0, "DHT11 ERROR");
			_delay_ms(1000);
			continue;
		}


		else 
		{
			
	// 			itoa ( I_RH, data, 10);
	// 			LCD_String_xy(0, 11, data);
	// 			
	// 			
	// 			itoa ( D_RH, data, 10);
	// 			LCD_String_xy(0, 12, data);
	// 			
	// 			itoa ( I_Temp, data, 10);
	// 			LCD_String_xy(1, 14, data);
	// 						
	// 			itoa ( D_Temp, data, 10);
	// 			LCD_String_xy(1, 15, data);
				char buffer[16];

				// ========= EP HIEN THI DO AM (0.5) =========
				int humi_int = I_RH;
				int humi_dec;

				if (humi_int % 2 == 0)
				humi_dec = 0;
				else
				humi_dec = 5;

				sprintf(buffer, "%d.%d %%", humi_int, humi_dec);
				LCD_String_xy(0, 7, buffer);

				// ========= EP HIEN THI NHIET DO (0.5) =========
				int temp_int = I_Temp;
				int temp_dec;

				if (temp_int % 2 == 0)
				temp_dec = 0;
				else
				temp_dec = 5;

				sprintf(buffer, "%d.%d C", temp_int, temp_dec);
				LCD_String_xy(1, 7, buffer);
		}
		_delay_ms(1000);
    }
}

