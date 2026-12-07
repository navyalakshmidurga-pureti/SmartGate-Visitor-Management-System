#include<LPC21xx.h>
#define LCD_DATA 0X0000FF00
#define LCD_RS (1<<16)
#define LCD_EN (1<<17)
#define SW1 (1<<18)
#define SW2 (1<<19)
#define ROW_MASK (0X0F<<16)
#define COL_MASK (0X0F<<20)
#define MAX_VISITORS 10
