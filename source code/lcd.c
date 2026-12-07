#include<LPC21xx.h>
#include "config.h"
#include "delay.h"
#include "lcd.h"
void LCD_Command(unsigned char cmd)
{
IOCLR0=LCD_DATA|LCD_RS;
IOSET0=((unsigned int)cmd<<8);
IOSET0=LCD_EN;
delay_ms(2);
IOCLR0=LCD_EN;
delay_ms(2);
}
void LCD_Data(unsigned char data)
{
IOCLR0=LCD_DATA;
IOSET0=((unsigned int)data<<8);
IOSET0=LCD_RS;
IOSET0=LCD_EN;
delay_ms(2);
IOCLR0=LCD_EN;
delay_ms(2);
}
void LCD_Init(void)
{
IODIR0|=LCD_DATA|LCD_RS|LCD_EN;
delay_ms(20);
LCD_Command(0x38);
LCD_Command(0x0C);
LCD_Command(0x06);
LCD_Command(0x01);
delay_ms(5);
}
void LCD_string(char *str)
{
while(*str)
{
LCD_Data(*str);
str++;
}
}
void LCD_Clear(void)
{
LCD_Command(0x01);
delay_ms(5);
}
void LCD_Goto(unsigned char row,unsigned char col)
{
if(row==0)
LCD_Command(0x80+col);
else
LCD_Command(0xC0+col);
}


