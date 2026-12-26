// Include the LPC21xx microcontroller register definitions
#include <LPC21xx.h>

// Include the GPIO pin configuration definitions
#include "config.h"

// Include the GPIO function declarations
#include "gpio.h"

// Function to initialize the GPIO pins
void GPIO_Init(void)
{
    // Configure SW1 and SW2 pins as input pins
    IODIR0 &= ~(SW1 | SW2);
}

// Function to check whether the visitor entry switch is pressed
int EntryPressed(void)
{
    // Check whether the SW1 pin is LOW
    if((IOPIN0 & SW1) == 0)

        // Return 1 if the entry switch is pressed
        return 1;

    // Return 0 if the entry switch is not pressed
    return 0;
}

// Function to check whether the visitor exit switch is pressed
int ExitPressed(void)
{
    // Check whether the SW2 pin is LOW
    if((IOPIN0 & SW2) == 0)

        // Return 1 if the exit switch is pressed
        return 1;

    // Return 0 if the exit switch is not pressed
    return 0;
}
