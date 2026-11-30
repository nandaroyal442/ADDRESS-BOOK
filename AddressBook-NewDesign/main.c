#include <stdio.h>          // Standard input/output header file.
#include "contact.h"        // Address Book function declarations.

int main()
{
    int choice;             // Stores the user's menu choice.
    AddressBook addressBook; // Creates an Address Book object.

    printf("\n");
    printf("******************************************************\n");
    printf("             WELCOME TO ADDRESS BOOK \n");
    printf("******************************************************\n");
    printf("Loading contacts...\n");
    printf("Please Wait...\n");

    // Initialize the address book.
    initialize(&addressBook);

    // Display the menu until the user chooses Exit.
    do
    {
        // Display the Address Book menu.
        printf("\n==============================");
        printf("\n    Address Book Menu\n");
        printf("==============================\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");

        // Read the user's choice.
        printf("----------------------------------------------------\n");
        printf("\nEnter your choice: ");
        if(scanf("%d", &choice)!=1)
        {
            while(getchar()!='\n');
            printf("Invalid option!Try Again...\n");
            continue;
        }
        getchar();


        // Execute the selected operation.
        switch (choice)
        {
            case 1:
                // Create a new contact.
                createContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;

            case 2:
                // Search for an existing contact.
                searchContact(&addressBook);
                break;

            case 3:
                // Edit an existing contact.
                editContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;

            case 4:
                // Delete an existing contact.
                deleteContact(&addressBook);
                saveContactsToFile(&addressBook);
                break;

            case 5:
            {
                int sortChoice;

                // Display sorting options.
                printf("\n==============================");
                printf("\n    Select sort criteria\n");
                printf("==============================\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");

                // Read the sorting choice.
                printf("\nEnter your choice: ");
                scanf("%d", &sortChoice);

                // Display all contacts based on the selected sorting option.
                listContacts(&addressBook, sortChoice);
                break;
            }

            case 6:
                // Save all contacts before exiting.
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);
                printf("==========================================================================\n");
                printf("            Thank you for using Address Book.\n");
                printf("==========================================================================\n");
                break;
            
            default:
                // Display an error for an invalid menu choice.
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 6);   // Repeat until the user selects Exit.

    // Terminate the program successfully.
    return 0;
}