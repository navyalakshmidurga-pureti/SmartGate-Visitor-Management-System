#include<LPC21xx.h>
#include "config.h"
#include "gpio.h"
void GPIO_Init(void)
{
IODIR0&=~(SW1|SW2);
}
int EntryPressed(void)
{
if((IOPIN0&SW1)==0)
return 1;
return 0;
}
int ExitPressed(void)
{
if((IOPIN0&SW2)==0)
return 1;
return 0;
}
