// Include the LPC21xx microcontroller register definitions
#include <LPC21xx.h>

// Include the delay function declarations
#include "delay.h"

// Include the LCD function declarations
#include "lcd.h"

// Include the keypad function declarations
#include "keypad.h"

// Include the GPIO function declarations
#include "gpio.h"

// Include the RTC function declarations and RTC_TIME structure
#include "rtc.h"

// Include the UART function declarations
#include "uart.h"

// Include the visitor database function declarations
#include "database.h"

// Include the visitor management function declarations
#include "visitor.h"

// Include the external interrupt function declarations
#include "interrupt.h"

// Include the administrator function declarations
#include "admin.h"

// Store the names of the seven days of the week
const char *days[7] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};

// Function to get a four-digit visitor ID through the keypad
int Get_Visitor_ID(char *id)
{
    // Initialize the visitor ID position counter
    int i = 0;

    // Declare a variable to store the pressed keypad character
    char ch;

    // Move the LCD cursor to the second row and first column
    LCD_Goto(1, 0);

    // Continuously read keypad input
    while(1)
    {
        // Return 0 if an administrator request is detected
        if(admin_request) return 0;

        // Read the character pressed on the keypad
        ch = Keypad_GetKey();

        // Check whether the pressed key is a digit and the ID has fewer than four digits
        if(ch >= '0' && ch <= '9' && i < 4)
        {
            // Store the entered digit in the visitor ID array
            id[i] = ch;

            // Display the entered digit on the LCD
            LCD_Data(ch);

            // Move to the next position in the ID array
            i++;
        }

        // Check whether the backspace key '*' is pressed and at least one digit is entered
        else if(ch == '*' && i > 0)
        {
            // Move back to the previous ID position
            i--;

            // Move the LCD cursor to the previous position
            LCD_Goto(1, i);

            // Clear the previously displayed digit
            LCD_Data(' ');

            // Return the LCD cursor to the cleared position
            LCD_Goto(1, i);
        }

        // Check whether '#' is pressed after entering exactly four digits
        else if(ch == '#' && i == 4)
        {
            // Add the null character to mark the end of the visitor ID string
            id[4] = '\0';

            // Return 1 to indicate successful ID entry
            return 1;
        }
    }
}

// Main function: controls the complete Smart Gate system
int main(void)
{
    // Declare an array to store the four-digit visitor ID and null character
    char id[5];

    // Initialize the operating mode to zero
    int mode = 0;

    // Initialize the previous seconds value to 99
    unsigned int last_sec = 99;

    // Initialize the counter used for alternating LCD display information
    int sec_count = 0;

    // Initialize the LCD row display toggle variable
    int toggle_row1 = 0;

    // Declare a structure to store the RTC date and time values
    RTC_TIME t;

    // Initialize the LCD module
    LCD_Init();

    // Initialize UART0 communication
    UART0_Init();

    // Initialize GPIO pins
    GPIO_Init();

    // Initialize the keypad module
    Keypad_Init();

    // Initialize the Real-Time Clock
    RTC_Init();

    // Initialize the visitor management system
    Visitor_Init();

    // Initialize External Interrupt 1 for administrator access
    EINT1_Init();

    // Clear the LCD display
    LCD_Clear();

    // Display the system ready message on the LCD
    LCD_string("SMARTGATE READY");

    // Send the system ready message through UART0
    UART0_TxString("SMARTGATE READY\r\n");

    // Wait for one second
    delay_ms(1000);

    // Clear the LCD display
    LCD_Clear();

    // Continuously execute the main program
    while(1)
    {
        // Check whether an administrator request has been received
        if(admin_request == 1)
        {
            // Clear the administrator request flag
            admin_request = 0;

            // Open the administrator menu
            Admin_Menu();

            // Clear the LCD after returning from the administrator menu
            LCD_Clear();

            // Reset the previous seconds value to refresh the display
            last_sec = 99;

            // Reset the LCD display counter
            sec_count = 0;

            // Reset the LCD row display toggle
            toggle_row1 = 0;
        }

        // Read the current date and time from the RTC
        RTC_Read(&t);

        // Check whether the seconds value has changed
        if(t.sec != last_sec)
        {
            // Update the previously stored seconds value
            last_sec = t.sec;

            // Move the LCD cursor to the first row and first column
            LCD_Goto(0, 0);

            // Display the tens digit of the hour
            LCD_Data('0' + t.hour / 10);

            // Display the units digit of the hour
            LCD_Data('0' + t.hour % 10);

            // Display the colon separator between hours and minutes
            LCD_Data(':');

            // Display the tens digit of the minutes
            LCD_Data('0' + t.min / 10);

            // Display the units digit of the minutes
            LCD_Data('0' + t.min % 10);

            // Display the colon separator between minutes and seconds
            LCD_Data(':');

            // Display the tens digit of the seconds
            LCD_Data('0' + t.sec / 10);

            // Display the units digit of the seconds
            LCD_Data('0' + t.sec % 10);

            // Display a space after the time
            LCD_string(" ");

            // Check whether the day of the week value is valid
            if(t.dow < 7)
                // Display the corresponding day name
                LCD_string((char *)days[t.dow]);

            // Execute this block if the day of the week value is invalid
            else
                // Display SUN as the default day name
                LCD_string("SUN");

            // Move the LCD cursor to the second row and first column
            LCD_Goto(1, 0);

            // Check whether the date and occupancy information should be displayed
            if(toggle_row1 == 0)
            {
                // Display the tens digit of the day
                LCD_Data('0' + t.day / 10);

                // Display the units digit of the day
                LCD_Data('0' + t.day % 10);

                // Display the date separator
                LCD_Data('/');

                // Display the tens digit of the month
                LCD_Data('0' + t.month / 10);

                // Display the units digit of the month
                LCD_Data('0' + t.month % 10);

                // Display the date separator
                LCD_Data('/');

                // Display the thousands digit of the year
                LCD_Data('0' + (t.year / 1000) % 10);

                // Display the hundreds digit of the year
                LCD_Data('0' + (t.year / 100) % 10);

                // Display the tens digit of the year
                LCD_Data('0' + (t.year / 10) % 10);

                // Display the units digit of the year
                LCD_Data('0' + t.year % 10);

                // Display a space followed by the visitor occupancy label
                LCD_string(" V:");

                // Display the tens digit of the current visitor occupancy
                LCD_Data('0' + Get_Occupancy() / 10);

                // Display the units digit of the current visitor occupancy
                LCD_Data('0' + Get_Occupancy() % 10);
            }

            // Execute this block when the alternate LCD message is selected
            else
            {
                // Display the entry and exit switch instructions
                LCD_string("SW1:IN  SW2:OUT");

                // UART transmission of the switch instructions is currently disabled
                // UART0_TxString("SW1:IN  SW2:OUT\r\n");
            }

            // Increment the counter whenever the LCD display is refreshed
            sec_count++;

            // Check whether the display has been updated three times
            if(sec_count >= 3)
            {
                // Reset the display counter
                sec_count = 0;

                // Toggle between the date/occupancy display and switch instructions
                toggle_row1 = !toggle_row1;
            }
        }

        // Reset the operating mode to zero before checking the switches
        mode = 0;

        // Check whether the visitor entry switch is pressed
        if(EntryPressed())
        {
            // Wait for 30 milliseconds to debounce the switch
            delay_ms(30);

            // Wait until the entry switch is released
            while(EntryPressed());

            // Set mode to 1 to indicate visitor entry
            mode = 1;

            // Clear the LCD display
            LCD_Clear();

            // Display the visitor ID entry instruction
            LCD_string("ENTER VISITOR ID");

            // Additional LCD instruction is currently disabled
            // LCD_Goto(1,0);

            // Additional LCD text is currently disabled
            // LCD_string("ENTER VISITOR ID:");

            // Send the visitor entry instruction through UART0
            UART0_TxString("SW1:ENTER VISITOR ID\r\n");
        }

        // Check whether the visitor exit switch is pressed
        else if(ExitPressed())
        {
            // Wait for 30 milliseconds to debounce the switch
            delay_ms(30);

            // Wait until the exit switch is released
            while(ExitPressed());

            // Set mode to 2 to indicate visitor exit
            mode = 2;

            // Clear the LCD display
            LCD_Clear();

            // Display the visitor exit ID instruction
            LCD_string("SW2: ENTER ID");

            // Additional LCD instruction is currently disabled
            // LCD_Goto(1,0);

            // Additional LCD text is currently disabled
            // LCD_string("EXIT ID:");

            // Send the visitor exit instruction through UART0
            UART0_TxString("SW2:EXIT ID\r\n");
        }

        // Check whether an entry or exit operation has been selected
        if(mode != 0)
        {
            // Read the visitor ID and check whether the entry was successful
            if(!Get_Visitor_ID(id))
            {
                // Clear the LCD display
                LCD_Clear();

                // Reset the previous seconds value to refresh the display
                last_sec = 99;

                // Reset the LCD display counter
                sec_count = 0;

                // Reset the LCD row display toggle
                toggle_row1 = 0;

                // Skip the remaining statements and restart the main loop
                continue;
            }

            // Check whether the entered visitor ID exists in the database
            if(Check_ID(id) == 0)
            {
                // Clear the LCD display
                LCD_Clear();

                // Display the invalid ID message
                LCD_string("INVALID ID");

                // Move the LCD cursor to the second row and first column
                LCD_Goto(1, 0);

                // Display the access denied message
                LCD_string("ACCESS DENIED");

                // Send the unauthorized visitor message through UART0
                UART0_TxString("UNAUTHORIZED ID=");

                // Send the entered visitor ID through UART0
                UART0_TxString(id);

                // Send a new line through UART0
                UART0_TxString("\r\n");
            }

            // Execute this block if the visitor ID is valid
            else
            {
                // Check whether the selected operation is visitor entry
                if(mode == 1)
                    // Process the visitor entry operation
                    Visitor_Entry(id);

                // Check whether the selected operation is visitor exit
                else if(mode == 2)
                    // Process the visitor exit operation
                    Visitor_Exit(id);
            }

            // Wait for 1.5 seconds before returning to the normal display
            delay_ms(1500);

            // Clear the LCD display
            LCD_Clear();

            // Reset the previous seconds value to refresh the display
            last_sec = 99;

            // Reset the LCD display counter
            sec_count = 0;

            // Reset the LCD row display toggle
            toggle_row1 = 0;
        }
    }
}
