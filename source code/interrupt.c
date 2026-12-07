#include<LPC21xx.h>
#include "interrupt.h"
volatile int admin_request=0;
void EINT1_ISR(void)__irq
{
admin_request=1;
EXTINT=(1<<1);
VICVectAddr=0;
}
void EINT1_Init(void)
{
PINSEL0&= ~(3<<6);
PINSEL0|=(3<<6);
EXTMODE|=(1<<1);
EXTPOLAR&=~(1<<1);
EXTINT=(1<<1);
VICIntSelect&=~(1<<5);
VICVectAddr0=(unsigned int)EINT1_ISR;
VICVectCntl0=(1<<5)|15;
VICIntEnable=(1<<15);
}



