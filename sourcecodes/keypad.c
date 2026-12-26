// Include the LPC21xx microcontroller register definitions
#include <LPC21xx.h>

// Include the keypad pin configuration definitions
#include "config.h"

// Include the delay function declarations
#include "delay.h"

// Include the keypad function declarations
#include "keypad.h"

// Define the keypad layout using a 4x4 character array
char key[4][4] =
{
    // Define the keys present in the first row
    {'1','2','3','A'},

    // Define the keys present in the second row
    {'4','5','6','B'},

    // Define the keys present in the third row
    {'7','8','9','C'},

    // Define the keys present in the fourth row
    {'*','0','#','D'}
};

// Function to initialize the keypad pins
void Keypad_Init(void)
{
    // Configure all row pins as output pins
    IODIR1 |= ROW_MASK;

    // Configure all column pins as input pins
    IODIR1 &= ~COL_MASK;

    // Set all row pins to HIGH initially
    IOSET1 = ROW_MASK;
}

// Function to scan the keypad and return the pressed key
char Keypad_GetKey(void)
{
    // Declare a variable to identify the current row
    int row, col;

    // Declare a variable to store the column input values
    unsigned int value;

    // Scan all four rows one by one
    for(row = 0; row < 4; row++)
    {
        // Set all row pins to HIGH before scanning the next row
        IOSET1 = ROW_MASK;

        // Set the currently selected row pin to LOW
        IOCLR1 = (1 << (16 + row));

        // Wait for 2 milliseconds to allow the signals to stabilize
        delay_ms(2);

        // Read the column pin values and shift them to the lower four bits
        value = (IOPIN1 & COL_MASK) >> 20;

        // Check all four columns in the selected row
        for(col = 0; col < 4; col++)
        {
            // Check whether the current column input is LOW
            if((value & (1 << col)) == 0)
            {
                // Wait for 20 milliseconds to debounce the key press
                delay_ms(20);

                // Check again whether the same column input is still LOW
                if(((IOPIN1 & COL_MASK) >> 20 & (1 << col)) == 0)
                {
                    // Wait until the pressed key is released
                    while(((IOPIN1 & COL_MASK) >> 20 & (1 << col)) == 0);

                    // Return the character corresponding to the pressed row and column
                    return key[row][col];
                }
            }
        }
    }

    // Return 0 when no key is pressed
    return 0;
}

