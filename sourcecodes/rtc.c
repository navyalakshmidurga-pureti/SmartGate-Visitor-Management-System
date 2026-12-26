// Include the LPC21xx microcontroller register definitions
#include <LPC21xx.h>
// Include the RTC function declarations and RTC_TIME structure
#include "rtc.h"
// Function to initialize the Real-Time Clock
void RTC_Init(void)
{
    // Disable the RTC before configuration
    CCR = 0X00;
    // Set the Clock Control Register bit 4
    // This enables the RTC calibration-related control bit
    CCR = (1 << 4);
    // Set bit 4 and bit 0 to enable the RTC
    CCR = (1 << 4) | 1;
}

// Function to read the current date and time from the RTC
void RTC_Read(RTC_TIME *t)
{
    // Read seconds from the RTC and store them in the structure
    t->sec = SEC;
    // Read minutes from the RTC and store them in the structure
    t->min = MIN;
    // Read hours from the RTC and store them in the structure
    t->hour = HOUR;
    // Read the day of the month from the RTC
    t->day = DOM;
    // Read the current month from the RTC
    t->month = MONTH;
    // Read the current year from the RTC
    t->year = YEAR;
    // Read the day of the week from the RTC
    t->dow = DOW;
}

// Function to set the date and time in the RTC
void RTC_Set(RTC_TIME *t)
{
    // Set the RTC control register to allow date and time configuration
    CCR = (1 << 4);

    // Set the seconds value in the RTC
    SEC = t->sec;

    // Set the minutes value in the RTC
    MIN = t->min;

    // Set the hours value in the RTC
    HOUR = t->hour;

    // Set the day of the month in the RTC
    DOM = t->day;

    // Set the month value in the RTC
    MONTH = t->month;

    // Set the year value in the RTC
    YEAR = t->year;

    // Set the day of the week in the RTC
    DOW = t->dow;

    // Enable the RTC after updating the date and time
    CCR = (1 << 4) | 1;
}

// Function to validate the date and time values
int RTC_Valid(RTC_TIME *t)
{
    // Check whether seconds or minutes exceed their valid range
    if(t->sec > 59 || t->min > 59)
        return 0;

    // Check whether hours exceed the 24-hour format range
    if(t->hour > 23)
        return 0;

    // Check whether the month is between 1 and 12
    if(t->month < 1 || t->month > 12)
        return 0;

    // Check whether the day is between 1 and 31
    if(t->day < 1 || t->day > 31)
        return 0;

    // Check whether the year is between 2000 and 2099
    if(t->year < 2000 || t->year > 2099)
        return 0;

    // Check whether the day of the week is between 0 and 6
    if(t->dow > 6)
        return 0;

    // Return 1 if all date and time values are valid
    return 1;
}
