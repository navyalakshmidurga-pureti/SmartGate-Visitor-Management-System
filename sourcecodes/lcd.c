// Include the LPC21xx microcontroller register definitions
#include <LPC21xx.h>

// Include the LCD pin configuration definitions
#include "config.h"

// Include the delay function declarations
#include "delay.h"

// Include the LCD function declarations
#include "lcd.h"

// Include the UART function declarations
#include "uart.h"

// Declare a variable to control UART mirroring (currently commented out)
// unsigned char uart_mirror;

// Function to send a command to the LCD
void LCD_Command(unsigned char cmd)
{
    // Clear the LCD data pins and RS pin before sending a command
    IOCLR0 = LCD_DATA | LCD_RS;

    // Place the command byte on the LCD data pins
    IOSET0 = ((unsigned int)cmd << 8);

    // Set the Enable pin to begin sending the command
    IOSET0 = LCD_EN;

    // Wait for 2 milliseconds
    delay_ms(2);

    // Clear the Enable pin to complete the command transfer
    IOCLR0 = LCD_EN;

    // Wait for 2 milliseconds to allow the LCD to process the command
    delay_ms(2);
}

// Function to send a character to the LCD
void LCD_Data(unsigned char data)
{
    // UART transmission of LCD data is currently disabled
    // if(uart_mirror)UART0_TxChar(data);

    // Clear the LCD data pins before placing the new character
    IOCLR0 = LCD_DATA;

    // Place the character data on the LCD data pins
    IOSET0 = ((unsigned int)data << 8);

    // Set RS to select the LCD data register
    IOSET0 = LCD_RS;

    // Set the Enable pin to begin sending the character
    IOSET0 = LCD_EN;

    // Wait for 2 milliseconds
    delay_ms(2);

    // Clear the Enable pin to complete the character transfer
    IOCLR0 = LCD_EN;

    // Wait for 2 milliseconds to allow the LCD to process the character
    delay_ms(2);
}

// Function to initialize the LCD
void LCD_Init(void)
{
    // Configure the LCD data pins, RS pin, and Enable pin as outputs
    IODIR0 |= LCD_DATA | LCD_RS | LCD_EN;

    // Wait for 20 milliseconds after power-up
    delay_ms(20);

    // Configure the LCD to use 8-bit data mode and two display lines
    LCD_Command(0x38);

    // Turn ON the display and turn OFF the cursor
    LCD_Command(0x0C);

    // Configure the LCD to automatically move the cursor to the next position
    LCD_Command(0x06);

    // Clear the LCD display
    LCD_Command(0x01);

    // Wait for 5 milliseconds to complete the initialization
    delay_ms(5);
}

// Function to display a complete string on the LCD
void LCD_string(char *str)
{
    // Continue the loop until the null character is reached
    while(*str)
    {
        // Display the current character on the LCD
        LCD_Data(*str);

        // Move the pointer to the next character in the string
        str++;
    }
}

// Function to clear the LCD display
void LCD_Clear(void)
{
    // UART transmission of a new line is currently disabled
    // if(uart_mirror)UART0_TxString("\r\n");

    // Send the clear display command to the LCD
    LCD_Command(0x01);

    // Wait for 5 milliseconds to allow the LCD to clear
    delay_ms(5);
}

// Function to move the LCD cursor to the specified row and column
void LCD_Goto(unsigned char row, unsigned char col)
{
    // UART transmission of a new line is currently disabled for the first column of the second row
    // if(uart_mirror && row == 1 && col == 0)UART0_TxString("\r\n");

    // Check whether the requested row is the first row
    if(row == 0)
        // Set the LCD cursor position using the first-row address
        LCD_Command(0x80 + col);

    // Execute this block when the requested row is the second row
    else
        // Set the LCD cursor position using the second-row address
        LCD_Command(0xC0 + col);
}
