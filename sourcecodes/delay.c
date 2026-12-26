// Include the delay function declarations
#include "delay.h"

// Function to generate a delay in milliseconds
void delay_ms(unsigned int ms)
{
    // Declare loop counter variables
    unsigned int i, j;

    // Repeat the outer loop for the specified number of milliseconds
    for(i = 0; i < ms; i++)
    {
        // Execute the inner loop to generate a time delay
        for(j = 0; j < 6000; j++);
    }
}
