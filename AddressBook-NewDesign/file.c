#include <stdio.h>          // Includes standard input/output functions.
#include "file.h"           // Includes file handling declarations.


/*=================================================================================
                                SAVING CONTACTS 
===================================================================================*/
/*-----------------------------------------------------------------------------------------------
* Function Name : saveContactsToFile
* Description   : Saves all contacts from the address book into the CSV file and displays
                a loading animation after successfully writing the data.
* Arguments     : AddressBook *addressBook - Pointer to the address book structure.
* Return Value  : None
*-----------------------------------------------------------------------------------------------*/

void saveContactsToFile(AddressBook *addressBook)
{
    //It stores the address of the opened file.
    FILE *fptr;             // Declare a file pointer.

    // Open the contact file in write mode.
    if ((fptr = fopen("contact.csv", "w")) == NULL)
    {
        // Print an error if the file cannot be opened.
        fprintf(stderr, "File not found\n");//fprintf() is used to write formatted data into a file.
        return;
    }

    // Write all contacts into the CSV file.
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fptr, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    // Close the file after writing.
    fclose(fptr);

    /*-------------------------------------------------------
                    LOADING ANIMATION
    -------------------------------------------------------*/
    // Spinner characters for the loading animation.
    char animation[] = "|/-\\";

    // Repeat the animation 20 times.
    for (int i = 0; i < 20; i++)
    {
        // Display the saving contacts message with the rotating spinner.
        printf("\rSaving Contacts... %c", animation[i % 4]);

        // Update the output immediately.
        fflush(stdout);

        // Create a small delay for the animation.
        for (int wait = 0xFFFFFF; wait--;);
    }

    // Clear the spinner and display the completion message.
    printf("\rSaving Contacts... Done!      \n");
}
    /*=================================================================================
                            LOADING CONTACTS
    ===================================================================================*/
/*-----------------------------------------------------------------------------------------------
* Function Name : loadContactsFromFile
* Description   : Loads all contacts from the CSV file into the address book during program
                  initialization.
* Arguments     : AddressBook *addressBook - Pointer to the address book structure.
* Return Value  : None
-----------------------------------------------------------------------------------------------*/

void loadContactsFromFile(AddressBook *addressBook)
{
    //It stores the address of the opened file.
    FILE *fptr;             // Declare a file pointer.

    // Open the contact file in read mode.
    if ((fptr = fopen("contact.csv", "a+")) == NULL)
    {
        // Print an error if the file is not found.
        fprintf(stderr, "File not found\n");
        return;
    }

    rewind(fptr);
    //fscanf() : is used to read formatted data from a file.
    // Read all contacts from the CSV file.
    while (fscanf(fptr, "%[^,],%[^,],%[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        // Increase the contact count after reading one contact.
        addressBook->contactCount++;
    }

    // Close the file after reading.
    fclose(fptr);
}

