#include <LPC21xx.h>
#include "uart.h"
// Function to initialize UART0
void UART0_Init(void)
{
    // Configure P0.0 as TXD0 and P0.1 as RXD0
    PINSEL0 |= 0X00000005;
    // Enable DLAB to access the baud rate divisor registers
    U0LCR = 0X83;
    // Set the lower byte of the baud rate divisor
    U0DLL = 98;
    // Set the higher byte of the baud rate divisor to zero
    U0DLM = 0;
    // Disable DLAB and configure 8-bit data, 1 stop bit, and no parity
    U0LCR = 0X03;
    // Enable UART FIFO and reset both receiver and transmitter FIFOs
    U0FCR = 0X07;
}

// Function to transmit a single character through UART0
void UART0_TxChar(char ch)
{
    // Wait until the Transmitter Holding Register is empty
    while((U0LSR & 0X20) == 0);
    // Load the character into the UART0 Transmit Holding Register
    U0THR = ch;
}

// Function to transmit a complete string through UART0
void UART0_TxString(char *str)
{
    // Continue the loop until the null character is reached
    while(*str)
    {
        // Transmit the current character
        UART0_TxChar(*str);
        // Move the pointer to the next character in the string
        str++;
    }
}
