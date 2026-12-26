// Include the administrator function declarations
#include "admin.h"

// Include the keypad function declarations
#include "keypad.h"

// Include the LCD function declarations
#include "lcd.h"

// Include the database function declarations
#include "database.h"

// Include the RTC function declarations and RTC_TIME structure
#include "rtc.h"

// Include the visitor management function declarations
#include "visitor.h"

// Include the delay function declarations
#include "delay.h"

// Include the UART function declarations
#include "uart.h"

// Include the external interrupt function declarations
#include "interrupt.h"

// Static function to read a numeric value from the keypad
// buf stores the entered digits, len specifies the required number of digits
// masked controls whether the entered digits are displayed as asterisks
static int Read_Number(char *buf, int len, int masked)
{
    // Initialize the digit counter
    int i = 0;

    // Declare a variable to store the pressed keypad character
    char ch;

    // Continuously read keypad input
    while(1)
    {
        // Read the character pressed on the keypad
        ch = Keypad_GetKey();

        // Check whether no key is pressed
        if(ch == 0)

            // Skip the remaining statements and read the next key
            continue;

        // Check whether the D key is pressed to cancel the operation
        if(ch == 'D')

            // Return 0 to indicate that the operation was cancelled
            return 0;

        // Check whether the backspace key '*' is pressed and digits are available
        if(ch == '*' && i > 0)
        {
            // Move back to the previous digit position
            i--;

            // Move the LCD cursor to the previous position
            LCD_Goto(1, i);

            // Clear the previously displayed character
            LCD_Data(' ');

            // Move the LCD cursor back to the cleared position
            LCD_Goto(1, i);

            // Skip the remaining statements and read the next key
            continue;
        }

        // Check whether the pressed key is a digit and the required length is not reached
        if(ch >= '0' && ch <= '9' && i < len)
        {
            // Store the entered digit in the buffer and increment the counter
            buf[i++] = ch;

            // Check whether the entered digit should be hidden
            if(masked)

                // Display an asterisk instead of the actual digit
                LCD_Data('*');

            // Execute this block when the entered digit should be visible
            else

                // Display the actual entered digit on the LCD
                LCD_Data(ch);
        }

        // Check whether '#' is pressed after entering the required number of digits
        if(ch == '#' && i == len)
        {
            // Add the null character to terminate the string
            buf[i] = '\0';

            // Return 1 to indicate successful input
            return 1;
        }
    }
}

// Static function to convert a numeric string into an unsigned integer
static unsigned int Convert(char *s)
{
    // Initialize the result variable to zero
    unsigned int n = 0;

    // Continue processing until the null character is reached
    while(*s)
    {
        // Convert the current digit character into an integer and add it to the result
        n = n * 10 + (*s - '0');

        // Move the pointer to the next character
        s++;
    }

    // Return the converted integer value
    return n;
}

// Static function to calculate the day of the week
static unsigned int Calculate_DOW(unsigned int d, unsigned int m, unsigned int y)
{
    // Store month-based values used in the day-of-week calculation algorithm
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};

    // Adjust the year when the month is January or February
    if(m < 3)

        // Decrease the year by one for January and February
        y -= 1;

    // Calculate and return the day of the week (0 = Sunday, 1 = Monday, etc.)
    return (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7;
}

// Static function to transmit the date through UART0
static void UART_PrintDate(RTC_TIME *t)
{
    // Transmit the tens digit of the day
    UART0_TxChar('0' + t->day / 10);

    // Transmit the units digit of the day
    UART0_TxChar('0' + t->day % 10);

    // Transmit the date separator
    UART0_TxChar('/');

    // Transmit the tens digit of the month
    UART0_TxChar('0' + t->month / 10);

    // Transmit the units digit of the month
    UART0_TxChar('0' + t->month % 10);

    // Transmit the date separator
    UART0_TxChar('/');

    // Transmit the thousands digit of the year
    UART0_TxChar('0' + (t->year / 1000) % 10);

    // Transmit the hundreds digit of the year
    UART0_TxChar('0' + (t->year / 100) % 10);

    // Transmit the tens digit of the year
    UART0_TxChar('0' + (t->year / 10) % 10);

    // Transmit the units digit of the year
    UART0_TxChar('0' + t->year % 10);
}

// Static function to transmit the time through UART0
static void UART_PrintTime(RTC_TIME *t)
{
    // Transmit the tens digit of the hour
    UART0_TxChar('0' + t->hour / 10);

    // Transmit the units digit of the hour
    UART0_TxChar('0' + t->hour % 10);

    // Transmit the time separator
    UART0_TxChar(':');

    // Transmit the tens digit of the minutes
    UART0_TxChar('0' + t->min / 10);

    // Transmit the units digit of the minutes
    UART0_TxChar('0' + t->min % 10);

    // Transmit the time separator
    UART0_TxChar(':');

    // Transmit the tens digit of the seconds
    UART0_TxChar('0' + t->sec / 10);

    // Transmit the units digit of the seconds
    UART0_TxChar('0' + t->sec % 10);
}

// Function to display and manage the administrator menu
void Admin_Menu(void)
{
    // Declare an array to store the four-digit administrator password
    char pass[5];

    // Declare an array to store the date or time input
    char data[9];

    // Declare a variable to store the pressed keypad character
    char ch;

    // Initialize the password attempt counter
    int attempts = 0;

    // Declare RTC structures to store the current and previous date/time
    RTC_TIME t, old_t;

    // Clear the LCD display
    LCD_Clear();

    // Display the password entry instruction on the LCD
    LCD_string("ENTER PASSWORD");

    // Send the password entry instruction through UART0
    UART0_TxString("ADMIN: ENTER PASSWORD\r\n");

    // Move the LCD cursor to the second row and first column
    LCD_Goto(1, 0);

    // Allow a maximum of three password attempts
    while(attempts < 3)
    {
        // Read the four-digit password with masked display
        if(!Read_Number(pass, 4, 1))
        {
            // Clear the administrator request flag
            admin_request = 0;

            // Exit the administrator menu
            return;
        }

        // Check whether the entered password matches the stored password
        if(Check_Password(pass))

            // Exit the password checking loop when the password is correct
            break;

        // Increment the password attempt counter
        attempts++;

        // Clear the LCD display
        LCD_Clear();

        // Display the incorrect password message
        LCD_string("WRONG PASSWORD");

        // Send the incorrect password message through UART0
        UART0_TxString("WRONG PASSWORD\r\n");

        // Wait for one second
        delay_ms(1000);

        // Clear the LCD display
        LCD_Clear();

        // Display the password entry instruction again
        LCD_string("ENTER PASSWORD");

        // Move the LCD cursor to the second row and first column
        LCD_Goto(1, 0);
    }

    // Check whether all three password attempts were unsuccessful
    if(attempts == 3)
    {
        // Declare a variable for the lockout countdown
        int sec;

        // Clear the LCD display
        LCD_Clear();

        // Display the access locked message
        LCD_string("ACCESS LOCKED");

        // Send the administrator lockout message through UART0
        UART0_TxString("ADMIN LOCKOUT\r\n");

        // Start a 30-second countdown
        for(sec = 30; sec > 0; sec--)
        {
            // Move the LCD cursor to the second row and first column
            LCD_Goto(1, 0);

            // Display the countdown label
            LCD_string("WAIT: ");

            // Display the tens digit of the remaining seconds
            LCD_Data('0' + sec / 10);

            // Display the units digit of the remaining seconds
            LCD_Data('0' + sec % 10);

            // Display the seconds unit
            LCD_string("s ");

            // Wait for one second
            delay_ms(1000);
        }

        // Send the lockout completion message through UART0
        UART0_TxString("TIME IS OVER\r\n");

        // Clear the administrator request flag
        admin_request = 0;

        // Exit the administrator menu
        return;
    }

    // Send the administrator authentication success message through UART0
    UART0_TxString("ADMIN AUTH SUCCESS\r\n");

    // Continuously display and process the administrator menu
    while(1)
    {
        // Clear the LCD display
        LCD_Clear();

        // Display the date and time menu options
        LCD_string("1=DATA 2=TIME");

        // Move the LCD cursor to the second row and first column
        LCD_Goto(1, 0);

        // Display the exit option
        LCD_string("D=EXIT");

        // Send the administrator menu options through UART0
        UART0_TxString("ADMIN MENU: 1=DATE 2=TIME D=EXIT\r\n");

        // Read keypad input until a key is pressed
        do {
            // Read the pressed keypad character
            ch = Keypad_GetKey();
        } while(ch == 0);

        // Check whether the administrator wants to exit the menu
        if(ch == 'D')

            // Exit the administrator menu loop
            break;

        // Check whether option 1 is selected to update the date
        if(ch == '1')
        {
            // Clear the LCD display
            LCD_Clear();

            // Display the required date input format
            LCD_string("DDMMYYYY");

            // Move the LCD cursor to the second row and first column
            LCD_Goto(1, 0);

            // Read the date as an eight-digit number
            if(!Read_Number(data, 8, 0))

                // Return to the administrator menu if input is cancelled
                continue;

            // Read the current RTC date and time before updating
            RTC_Read(&old_t);

            // Copy the existing RTC values into the temporary structure
            t = old_t;

            // Convert the last four digits of the input into the year
            t.year = Convert(data + 4);

            // Terminate the year substring
            data[4] = '\0';

            // Convert the third and fourth digits into the month
            t.month = Convert(data + 2);

            // Terminate the month substring
            data[2] = '\0';

            // Convert the first two digits into the day
            t.day = Convert(data);

            // Check whether the entered date and existing time values are valid
            if(RTC_Valid(&t))
            {
                // Calculate the day of the week for the new date
                t.dow = Calculate_DOW(t.day, t.month, t.year);

                // Update the RTC with the new date and existing time
                RTC_Set(&t);

                // Clear the LCD display
                LCD_Clear();

                // Display the date updated confirmation message
                LCD_string("DATE UPDATED");

                // Send the old date label through UART0
                UART0_TxString("OLD DATE: ");

                // Transmit the previous date through UART0
                UART_PrintDate(&old_t);

                // Send a new line and the new date label through UART0
                UART0_TxString("\r\nNEW DATE: ");

                // Transmit the updated date through UART0
                UART_PrintDate(&t);

                // Send the date updated confirmation message through UART0
                UART0_TxString(" - DATE UPDATED\r\n");
            }

            // Execute this block if the entered date is invalid
            else
            {
                // Clear the LCD display
                LCD_Clear();

                // Display the invalid date message
                LCD_string("INVALID DATE");

                // Send the invalid date message through UART0
                UART0_TxString("INVALID DATE\r\n");
            }

            // Wait for 1.5 seconds before returning to the menu
            delay_ms(1500);
        }

        // Check whether option 2 is selected to update the time
        if(ch == '2')
        {
            // Clear the LCD display
            LCD_Clear();

            // Display the required time input format
            LCD_string("HHMMSS");

            // Move the LCD cursor to the second row and first column
            LCD_Goto(1, 0);

            // Read the time as a six-digit number
            if(!Read_Number(data, 6, 0))

                // Return to the administrator menu if input is cancelled
                continue;

            // Read the current RTC date and time before updating
            RTC_Read(&old_t);

            // Copy the existing RTC values into the temporary structure
            t = old_t;

            // Convert the last two digits of the input into seconds
            t.sec = Convert(data + 4);

            // Terminate the seconds substring
            data[4] = '\0';

            // Convert the third and fourth digits into minutes
            t.min = Convert(data + 2);

            // Terminate the minutes substring
            data[2] = '\0';

            // Convert the first two digits into hours
            t.hour = Convert(data);

            // Check whether the entered time and existing date values are valid
            if(RTC_Valid(&t))
            {
                // Update the RTC with the new time and existing date
                RTC_Set(&t);

                // Clear the LCD display
                LCD_Clear();

                // Display the time updated confirmation message
                LCD_string("TIME UPDATED");

                // Send the old time label through UART0
                UART0_TxString("OLD TIME: ");

                // Transmit the previous time through UART0
                UART_PrintTime(&old_t);

                // Send a new line and the new time label through UART0
                UART0_TxString("\r\nNEW TIME: ");

                // Transmit the updated time through UART0
                UART_PrintTime(&t);

                // Send the time updated confirmation message through UART0
                UART0_TxString(" - TIME UPDATED\r\n");
            }

            // Execute this block if the entered time is invalid
            else
            {
                // Clear the LCD display
                LCD_Clear();

                // Display the invalid time message
                LCD_string("INVALID TIME");

                // Send the invalid time message through UART0
                UART0_TxString("INVALID TIME\r\n");
            }

            // Wait for 1.5 seconds before returning to the menu
            delay_ms(1500);
        }
    }

    // Clear the administrator request flag after exiting the menu
    admin_request = 0;

    // Send the administrator session closed message through UART0
    UART0_TxString("ADMIN SESSION CLOSED\r\n");
}
