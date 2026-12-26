#include<string.h>
#include "visitor.h"
#include "rtc.h"
#include "lcd.h"
#include "uart.h"
#include "delay.h"
// Define maximum number of visitors as 10
#define MAX 10
// Define a structure to store visitor information
typedef struct
{
    // Store visitor ID as a string of maximum 4 characters plus null character
    char id[5];
    // Store visitor status: 1 means inside and 0 means outside
    int inside;
    // Store the visitor's entry time
    RTC_TIME entry;
} VISITOR;
// Create an array to store information of 10 visitors
VISITOR v[MAX];
// Initialize the current occupancy count to zero
int occupancy = 0;
// Function to initialize visitor records
void Visitor_Init(void)
{
    // Declare a variable for loop iteration
    int i;
    // Set the initial occupancy count to zero
    occupancy = 0;
    // Repeat the loop for all 10 visitor records
    for(i = 0; i < MAX; i++)
    {
        // Set the first character of ID to null to indicate an empty record
        v[i].id[0] = '\0';
        // Set visitor status to 0, meaning the visitor is outside
        v[i].inside = 0;
    }
}
// Function to find a visitor using their ID
int Find_Visitor(char *id)
{
    // Declare a variable for loop iteration
    int i;
    // Search through all visitor records
    for(i = 0; i < MAX; i++)
    {
        // Compare the stored visitor ID with the given ID
        if(strcmp(v[i].id, id) == 0)
            // Return the array index if the IDs match
            return i;
    }
    // Return -1 if the visitor ID is not found
    return -1;
}

// Function to check whether a visitor is currently inside
int Is_Inside(char *id)
{
    // Find the visitor's position in the visitor array
    int i = Find_Visitor(id);
    // Check whether the visitor exists and their inside status is 1
    if(i >= 0 && v[i].inside == 1)
    {
        // Return 1 if the visitor is inside
        return 1;
    }
    // Return 0 if the visitor is not inside
    return 0;
}

// Function to get the current number of visitors inside
int Get_Occupancy(void)
{
    // Return the current occupancy count
    return occupancy;
}

// Function to register a visitor's entry
void Visitor_Entry(char *id)
{
    // Declare a variable to store the visitor's array index
    int i;
    // Declare an RTC_TIME variable to store the current time
    RTC_TIME t;
    // Search for the visitor using the given ID
    i = Find_Visitor(id);
    // Check whether the visitor ID is not already registered
    if(i == -1)
    {
        // Search for an empty visitor record
        for(i = 0; i < MAX; i++)
        {
            // Check whether the current visitor record is empty
            if(v[i].id[0] == '\0')
                // Stop the loop when an empty record is found
                break;
        }
    }

    // Check whether all visitor records are occupied
    if(i == MAX)
    {
        // Clear the LCD display
        LCD_Clear();
        // Display RECORD FULL on the LCD
        LCD_string("RECORD FULL");
        // Send RECORD FULL message through UART
        UART0_TxString("RECORD FULL\r\n");
        // Exit the function
        return;
    }
    // Check whether the visitor is already inside
    if(v[i].inside == 1)
    {
        // Clear the LCD display
        LCD_Clear();
        // Display DUPLICATE ENTRY on the LCD
        LCD_string("DUPLICATE ENTRY");
        // Send DUPLICATE ENTRY message through UART
        UART0_TxString("DUPLICATE ENTRY\r\n");
        // Exit the function
        return;
    }
    // Copy the given visitor ID into the visitor record
    strcpy(v[i].id, id);
    // Read the current RTC time into variable t
    RTC_Read(&t);
    // Store the current time as the visitor's entry time
    v[i].entry = t;
    // Set visitor status to 1, meaning the visitor is inside
    v[i].inside = 1;
    // Increase the occupancy count by one
    occupancy++;
    // Clear the LCD display
    LCD_Clear();
    // Display ENTRY SUCCESS on the LCD
    LCD_string("ENTRY SUCCESS");
    // Send a new line through UART
    UART0_TxString("\r\n");
    // Send the visitor ID label through UART
    UART0_TxString("ENTRY ID =");
    // Send the visitor ID through UART
    UART0_TxString(id);
    // Send the TIME label through UART
    UART0_TxString("TIME=");
    // Send the tens digit of the hour through UART
    UART0_TxChar('0' + t.hour / 10);
    // Send the units digit of the hour through UART
    UART0_TxChar('0' + t.hour % 10);
    // Send a colon separator through UART
    UART0_TxChar(':');
    // Send the tens digit of the minute through UART
    UART0_TxChar('0' + t.min / 10);
    // Send the units digit of the minute through UART
    UART0_TxChar('0' + t.min % 10);
    // Send a colon separator through UART
    UART0_TxChar(':');
    // Send the tens digit of the second through UART
    UART0_TxChar('0' + t.sec / 10);
    // Send the units digit of the second through UART
    UART0_TxChar('0' + t.sec % 10);
    // Send a new line through UART
    UART0_TxString("\r\n");
}

// Function to register a visitor's exit
void Visitor_Exit(char *id)
{
    // Declare a variable to store the visitor's array index
    int i;
    // Declare an RTC_TIME variable to store the current time
    RTC_TIME t;
    // Declare variables to store entry time, exit time and time difference in seconds
    long entry_sec, exit_sec, diff;
    // Declare variables to store duration in hours, minutes and seconds
    unsigned int dur_h, dur_m, dur_s;
    // Clear the LCD display
    LCD_Clear();
    // Search for the visitor using the given ID
    i = Find_Visitor(id);
    // Check whether the visitor does not exist or is already outside
    if(i == -1 || v[i].inside == 0)
    {
        // Clear the LCD display
        LCD_Clear();
        // Display INVALID EXIT on the LCD
        LCD_string("INVALID EXIT");
        // Exit the function
        return;
    }
    // Read the current RTC time into variable t
    RTC_Read(&t);
    // Set visitor status to 0, meaning the visitor has exited
    v[i].inside = 0;
    // Check whether occupancy is greater than zero
    if(occupancy > 0)
        // Decrease the occupancy count by one
        occupancy--;
    // Convert the visitor's entry time into total seconds
    entry_sec = (long)v[i].entry.hour * 3600 +(long)v[i].entry.min * 60 +v[i].entry.sec;
    // Convert the current exit time into total seconds
    exit_sec = (long)t.hour * 3600 +(long)t.min * 60 + t.sec;
    // Calculate the total time spent inside in seconds
    diff = exit_sec - entry_sec;
    // Check whether the exit time is on the next day
    if(diff < 0)
        // Add the total seconds in one day to handle midnight crossing
        diff += 86400;
    // Convert total seconds into hours
    dur_h = diff / 3600;
    // Calculate the remaining minutes after removing complete hours
    dur_m = (diff % 3600) / 60;
    // Calculate the remaining seconds after removing complete minutes
    dur_s = diff % 60;
    // Clear the LCD display
    LCD_Clear();
    // Display EXIT SUCCESS on the LCD
    LCD_string("EXIT SUCCESS");
    // Move the LCD cursor to the second row and first column
    LCD_Goto(1, 0);
    // Display DUR: label on the LCD
    LCD_string("DUR: ");
    // Display the tens digit of duration hours
    LCD_Data('0' + dur_h / 10);
    // Display the units digit of duration hours
    LCD_Data('0' + dur_h % 10);
    // Display a colon separator
    LCD_Data(':');
    // Display the tens digit of duration minutes
    LCD_Data('0' + dur_m / 10);
    // Display the units digit of duration minutes
    LCD_Data('0' + dur_m % 10);
    // Display a colon separator
    LCD_Data(':');
    // Display the tens digit of duration seconds
    LCD_Data('0' + dur_s / 10);
    // Display the units digit of duration seconds
    LCD_Data('0' + dur_s % 10);
    // Send the EXIT ID label through UART
    UART0_TxString("EXIT ID =");
    // Send the visitor ID through UART
    UART0_TxString(id);
    // Send the TIME label through UART
    UART0_TxString("TIME=");
    // Send the tens digit of exit hour through UART
    UART0_TxChar('0' + t.hour / 10);
    // Send the units digit of exit hour through UART
    UART0_TxChar('0' + t.hour % 10);
    // Send a colon separator through UART
    UART0_TxChar(':');
    // Send the tens digit of exit minute through UART
    UART0_TxChar('0' + t.min / 10);
    // Send the units digit of exit minute through UART
    UART0_TxChar('0' + t.min % 10);
    // Send a colon separator through UART
    UART0_TxChar(':');
    // Send the tens digit of exit second through UART
    UART0_TxChar('0' + t.sec / 10);
    // Send the units digit of exit second through UART
    UART0_TxChar('0' + t.sec % 10);
    // Send a new line through UART
    UART0_TxString("\r\n");
    // Send the DURATION label through UART
    UART0_TxString("DURATION=");
    // Send the tens digit of duration hours through UART
    UART0_TxChar('0' + dur_h / 10);
    // Send the units digit of duration hours through UART
    UART0_TxChar('0' + dur_h % 10);
    // Send a colon separator through UART
    UART0_TxChar(':');
    // Send the tens digit of duration minutes through UART
    UART0_TxChar('0' + dur_m / 10);
    // Send the units digit of duration minutes through UART
    UART0_TxChar('0' + dur_m % 10);
    // Send a colon separator through UART
    UART0_TxChar(':');
	
    // Send the tens digit of duration seconds through UART
    UART0_TxChar('0' + dur_s / 10);
    // Send the units digit of duration seconds through UART
    UART0_TxChar('0' + dur_s % 10);
    // Send a new line through UART
    UART0_TxString("\r\n");
    // Wait for 3000 milliseconds (3 seconds)
    delay_ms(3000);
}

