// Include the LPC21xx microcontroller register definitions
#include <LPC21xx.h>

// Include the external interrupt function declarations
#include "interrupt.h"

// Declare a global volatile variable to indicate an administrator request
volatile int admin_request = 0;

// Interrupt Service Routine for External Interrupt 1
void EINT1_ISR(void)__irq
{
    // Set the administrator request flag when External Interrupt 1 occurs
    admin_request = 1;

    // Clear the External Interrupt 1 interrupt flag
    EXTINT = (1 << 1);

    // Inform the VIC that the interrupt service routine has been completed
    VICVectAddr = 0;
}

// Function to initialize External Interrupt 1
void EINT1_Init(void)
{
    // Clear the function selection bits for the EINT1 pin
    PINSEL0 &= ~(3 << 6);

    // Configure the corresponding pin as External Interrupt 1 (EINT1)
    PINSEL0 |= (3 << 6);

    // Configure External Interrupt 1 to operate in edge-sensitive mode
    EXTMODE |= (1 << 1);

    // Configure External Interrupt 1 to trigger on a falling edge
    EXTPOLAR &= ~(1 << 1);

    // Clear any pending External Interrupt 1 interrupt flag
    EXTINT = (1 << 1);

    // Configure External Interrupt 1 as an IRQ interrupt instead of FIQ
    VICIntSelect &= ~(1 << 5);

    // Assign the EINT1 interrupt service routine to VIC vector slot 0
    VICVectAddr0 = (unsigned int)EINT1_ISR;

    // Enable VIC vector slot 0 and assign interrupt source number 15 (EINT1)
    VICVectCntl0 = (1 << 5) | 15;

    // Enable External Interrupt 1 in the VIC
    VICIntEnable = (1 << 15);
}



