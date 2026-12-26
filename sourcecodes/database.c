// Include the string handling functions such as strcmp()
#include <string.h>

// Include the database function declarations
#include "database.h"

// Declare an array of pointers containing 11 valid visitor IDs
const char *ids[11] =
{
    // Store the first five valid visitor IDs
    "1001", "1002", "1003", "1004", "1005",

    // Store the remaining six valid visitor IDs
    "1006", "1007", "1008", "1009", "1010", "1011"
};

// Declare a constant character array to store the administrator password
const char password[] = "3333";

// Function to check whether the entered visitor ID exists in the database
int Check_ID(char *id)
{
    // Declare a variable to iterate through the visitor ID array
    int i;

    // Loop through all 11 stored visitor IDs
    for(i = 0; i < 11; i++)
    {
        // Compare the entered ID with the current stored ID
        if(strcmp(id, ids[i]) == 0)

            // Return 1 if both IDs match
            return 1;
    }

    // Return 0 if the entered ID does not match any stored ID
    return 0;
}

// Function to check whether the entered administrator password is correct
int Check_Password(char *pass)
{
    // Compare the entered password with the stored administrator password
    if(strcmp(pass, password) == 0)

        // Return 1 if the passwords match
        return 1;

    // Return 0 if the passwords do not match
    return 0;
}
