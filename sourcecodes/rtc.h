// Structure to store the RTC (Real-Time Clock) date and time values
typedef struct
{
    // Variable to store seconds
    unsigned int sec;

    // Variable to store minutes
    unsigned int min;

    // Variable to store hours
    unsigned int hour;

    // Variable to store the day of the month
    unsigned int day;

    // Variable to store the month
    unsigned int month;

    // Variable to store the year
    unsigned int year;

    // Variable to store the day of the week
    unsigned int dow;

} RTC_TIME;

// Function declaration to initialize the RTC module
void RTC_Init(void);

// Function declaration to read the current RTC values into the structure
void RTC_Read(RTC_TIME *t);

// Function declaration to set the RTC date and time using the structure
void RTC_Set(RTC_TIME *t);

// Function declaration to validate the RTC date and time values
int RTC_Valid(RTC_TIME *t);
