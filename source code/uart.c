#include<LPC21xx.h>
#include "uart.h"
void UART0_Init(void)
{
PINSEL0|=0X00000005;
U0LCR=0X83;
U0DLL=98;
U0DLM=0;
U0LCR=0X03;
U0FCR=0X07;
}
void UART0_TxChar(char ch)
{
while((U0LSR&0X20)==0);
U0THR=ch;
}
void UART0_TxString(char *str)
{
while(*str)
{
UART0_TxChar(*str);
str++;
}
}