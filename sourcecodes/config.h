// Header file containing register definitions for the LPC21xx microcontroller
#include<LPC21xx.h>

// Macro definition for the LCD data pins connected to P0.8 to P0.15
#define LCD_DATA 0X0000FF00

// Macro definition for the LCD Register Select (RS) pin connected to P0.16
#define LCD_RS (1<<16)

// Macro definition for the LCD Enable (EN) pin connected to P0.17
#define LCD_EN (1<<17)

// Macro definition for switch 1 connected to P0.18
#define SW1 (1<<18)

// Macro definition for switch 2 connected to P0.19
#define SW2 (1<<19)

// Macro definition for the keypad row pins connected to P0.16 to P0.19
#define ROW_MASK (0X0F<<16)

// Macro definition for the keypad column pins connected to P0.20 to P0.23
#define COL_MASK (0X0F<<20)

// Macro definition for the maximum number of visitors allowed
#define MAX_VISITORS 10
