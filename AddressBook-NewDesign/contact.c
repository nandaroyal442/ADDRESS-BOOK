/*
 Name          : P.NANDA KISHORE
 Batch Number  : 26012B
 Roll Number   : 26012B_063
 Starting Date : 09-07-2026
 Ending Date   : 29-07-2026
 DESCRIPTION:
 The Address Book project is a menu-driven C application used to store, search, edit, delete, and manage contact details. 
 It stores all contact information in a CSV file for permanent storage.

 Sample Input:

 ================== ADDRESS BOOK MENU ==================

 1. Create Contact
 2. Search Contact
 3. Edit Contact
 4. Delete Contact
 5. List Contacts
 6. Save & Exit

 Enter your choice : 1

 Enter Name        :
 Enter Phone No    :
 Enter Email ID    :

 -------------------------------------------------------

 Enter your choice : 2

 Search Menu

 1. Search by Name
 2. Search by Phone Number
 3. Search by Email ID
 4. Exit Search

 Enter your choice :

 -------------------------------------------------------

 Enter your choice : 3

 Edit Menu

 1. Edit Contact
 2. Exit Edit

 Enter your choice :

 -------------------------------------------------------

 Enter your choice : 4

 Delete Menu

 1. Delete Contact
 2. Exit Delete

 Enter your choice :

 -------------------------------------------------------

 Enter your choice : 5

 List Menu

 1. Sort by Name
 2. Sort by Phone Number
 3. Sort by Email ID
 4. Exit List

 Enter your choice :

 -------------------------------------------------------

 Enter your choice : 6

 Sample Output:

 Creating Contact... Done!
 Contact Created Successfully.

 Searching Contact... Done!
 Matching Contact(s) Displayed.

 Updating Contact... Done!
 Contact Updated Successfully.

 Deleting Contact... Done!
 Contact Deleted Successfully.

 Saving Contacts... Done!
 Contacts Saved Successfully.

 Program Exited Successfully.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#include "contact.h"
#include "file.h"
#include "populate.h"

//Declare the gloabal varibles
int flag;
int size;
int position[MAX_CONTACTS];

/*===========================================================
                    NAME VALIDATION
===========================================================*/
 //--------------------------------------------------------------------------
// Name Validation
// Checks that:
// 1. Name contains at least 3 characters.
// 2. Name contains only alphabets and spaces.
// 3. Name is unique.
//--------------------------------------------------------------------------

int isValidName(char *name, AddressBook *addressBook)
{
    int i;

    // Check whether the name contains at least 3 characters
    if(strlen(name) < 3)
    {
        printf("\nName must contain atleast 3 characters.\n\n");
        return 0;
    }

    // Check each character of the name
    for(i = 0; name[i] != '\0'; i++)
    {
        // Allow only alphabets and spaces
        if(isalpha(name[i]) || name[i] == ' ')
        {
            continue;
        }
        else
        {
            printf("\nName must contain only alphabets and spaces.\n\n");
            return 0;
        }
    }

    // Check whether the name already exists
    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcasecmp(name, addressBook->contacts[i].name) == 0)
        {
            printf("\nName already exists.\n\n");
            return 0;
        }
    }

    return 1;

        // Check whether the name already exists 
    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcasecmp(name, addressBook->contacts[i].name) == 0)
        {
        printf("\nName already exists.\n\n");
        return 0;
        }
    }
    

    return 1;       // Return success when the name is valid
}

/*===========================================================
                    PHONE VALIDATION
===========================================================*/
 //--------------------------------------------------------------------------
// Phone Number Validation
// Checks that:
// 1. Phone number contains exactly 10 digits.
// 2. First digit is between 6 and 9.
// 3. Phone number contains only digits.
// 4. Phone number is unique.
//--------------------------------------------------------------------------

//char *phone is used to access the phone number string for validation.
//AddressBook *addressBook is used to access all contacts in the address book so we can check for duplicate phone numbers and perform operations 
//like create, search, edit, and delete on the original data.

int isValidPhone(char *phone, AddressBook *addressBook)
{
    int i;

    // Check whether the phone number contains exactly 10 digits
    if(strlen(phone) != 10)
    {
        printf("\nPhone number must contain exactly 10 digits.\n\n");
        return 0;
    }

    // Check whether the first digit is between 6 and 9 
    if(phone[0] < '6' || phone[0] > '9')
    {
        printf("\nFirst digit must be between 6 and 9.\n\n");
        return 0;
    }

    // Check each digit of the phone number
    for(i = 0; phone[i] != '\0'; i++)
    {
        // Check whether the phone number contains only digits
        if(isdigit(phone[i]))
        {
            continue;
        }
        else
        {
            printf("\nPhone number must contain only digits.\n\n");
            return 0;
        }
    }

    // Check whether the phone number already exists
    for(i = 0; i < addressBook->contactCount; i++)
    {

        if(strcmp(phone,addressBook->contacts[i].phone)==0)
        {
            printf("\nPhone number already exists.\n\n");
            return 0;
        }
    }

    return 1;         // Return success when the phone number is valid
}

/*===========================================================
                    EMAIL VALIDATION
===========================================================*/
//--------------------------------------------------------------------------
// Email Validation
// Checks that:
// 1. Email ends with ".com".
// 2. Email contains exactly one '@'.
// 3. Email contains exactly one '.'.
// 4. '.' appears after '@'.
// 5. Email contains only lowercase letters and digits.
// 6. Email is unique.
//--------------------------------------------------------------------------

int isValidEmail(char *email, AddressBook *addressBook)
{

    int i;

    int atCount = 0;
    int dotCount = 0;
//"-1 is used as an initial value because it is not a valid string index.
// It indicates that @ or . has not been found yet."
    int atPosition = -1;
    int dotPosition = -1;

    char *domain;       //character pointer

    // Check whether the email is empty
    if(email[0] == '\0')
    {
        printf("\nEmail cannot be empty.\n\n");
        return 0;
    }

    // Check whether the username is empty
    if(email[0] == '@')
    {
        printf("\nUsername cannot be empty.\n\n");
        return 0;
    }

    // Find the ".com" domain in the email
    domain = strstr(email,".com");

    // Check whether the email contains a valid domain
    if(domain == NULL || strcmp(domain,".com") != 0)
    {
        printf("\nInvalid Domain.\n\n");
        return 0;
    }

    // Read each character of the email address
    for(i = 0; email[i] != '\0'; i++)
    {
        // Check whether the character is a lowercase alphabet
        if(email[i] >= 'a' && email[i] <= 'z')
        {
            continue;
        }
        // Check whether the character is a digit
        else if(email[i] >= '0' && email[i] <= '9')
        {
            continue;
        }
        // Count the '@' symbol 
        else if(email[i] == '@')
        {
            atCount++;

            atPosition = i;
        }
        // Count the '.' symbol
        else if(email[i] == '.')
        {
            dotCount++;

            dotPosition = i;
        }
        // Check whether the email contains spaces
        else if(email[i] == ' ')
        {
            printf("\nSpace is not allowed in Email.\n\n");
            return 0;
        }
        // Check whether the email contains uppercase letters
        else if(email[i] >= 'A' && email[i] <= 'Z')
        {
            printf("\nOnly lowercase letters are allowed.\n\n");
            return 0;
        }
            
        else
        {
            printf("\nInvalid symbol in Email.\n\n");
            return 0;
        }
    }
    // Check whether the email contains exactly one '@' symbol
    if(atCount != 1)
    {
        printf("\nEmail must contain exactly one @ symbol.\n\n");
        return 0;
    }
    // Check whether the email contains exactly one '.' symbol
    if(dotCount != 1)
    {
        printf("\nEmail must contain exactly one dot.\n\n");
        return 0;
    }
    // Check whether the dot appears after the '@' symbol
    if(dotPosition < atPosition)
    {
        printf("\nDot must appear after @ symbol.\n\n");
        return 0;
    }
    // Check whether at least one character exists between '@' and '.'
    if(dotPosition - atPosition <= 1)
    //if(email[i] == '.' && atCount == 1)
    {
        printf("\nInvalid Email format.\n\n");
        return 0;
    }

    for(i = 0; i < addressBook->contactCount; i++)
    {
        // Check whether the email address already exists
        if(strcmp(email,addressBook->contacts[i].email)==0)
        {
            printf("\nEmail already exists.\n\n");
            return 0;
        }
    }

    return 1;       // Return success when the email is valid
}


/*===========================================================
                    LIST CONTACTS
===========================================================*/

/*
 * Function Name : listContacts
 * Description   : Displays the contact list by sorting the contacts
 *                 based on Name, Phone Number, or Email ID.
 * Arguments     : AddressBook *addressBook
 *                 - Pointer to the address book structure.
 * Return Value  : None
 */

void listContacts(AddressBook *addressBook,int SortCriteria)
{
    // Variable to store the user's sorting choice
    int choice;
    int i,j;

    Contact temp;

    //Display the menu for selecting the sorting criteria
    printf("\n==============================");
    printf("\n      SORT CONTACTS \n");
    printf("==============================\n");
    do
    {
        // Intialize flag to indicate valid execution
        flag = 1;

        //printf("\n-------- SORT CONTACTS --------\n");

        printf("1. Sort by Name\n");
        printf("2. Sort by Phone\n");
        printf("3. Sort by Email\n");
        printf("4. Exit\n");

        // Read the user's choice
        printf("\nEnter your choice : ");
        if(scanf("%d",&choice)!=1)
        {
            while(getchar()!='\n');

            printf("\n\nInvalid option!Try Again...\n\n");

            flag++;
            continue;
        }
        getchar();      // Remove the newline character from the input buffer.

        // Execute the selected sorting option
        switch(choice)
        {
            // Inform the user that contacts are being sorted by name
            //printf("\nSorting contacts by Name:\n\n");

            case 1:
                // Perform Bubble sort based on contacts names
                for(i=0;i<addressBook->contactCount-1;i++)
                {
                    // compare adjacent contacts in each pass
                    for(j=0;j<addressBook->contactCount-i-1;j++)
                    {
                        // compare two names alphabetically
                        if(strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name)>0)
                        {
                            // Swap the contacts if they are in the Wrong order
                            temp=addressBook->contacts[j];
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                            addressBook->contacts[j+1]=temp;
                        }
                    }
                }

                break;

            /*-------------------------------------------------------------------------------------------------------*/

            case 2:
                // Inform the user that contacts are being sorted by phone number
                printf("\nSorting contacts by Phone\n");

                // Perform Bubble Sort based on phone numbers
                for(i=0;i<addressBook->contactCount-1;i++)
                {
                    //  Compare adjacent phone numbers
                    for(j=0;j<addressBook->contactCount-i-1;j++)
                    {
                        // Compare phone numbers as strings
                        if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone)>0)
                        {
                            // Swap the contacts if phone numbers are out of order
                            temp=addressBook->contacts[j];
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                            addressBook->contacts[j+1]=temp;
                        }
                    }
                }
                break;
            /*---------------------------------------------------------------------------------------------------*/

            case 3:
                // Inform the user that contacts are being sorted by email
                printf("\nSorting contacts by Email: \n\n");

                // Perform Bubble Sort based on email IDs
                for(i=0;i<addressBook->contactCount-1;i++)
                {
                    // Compare adjacent email addresses
                    for(j=0;j<addressBook->contactCount-i-1;j++)
                    {
                        // Compare email IDs alphabetically
                        if(strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email)>0)
                        {
                            // Swap the contacts if email IDs are out of order
                            temp=addressBook->contacts[j];
                            addressBook->contacts[j]=addressBook->contacts[j+1];
                            addressBook->contacts[j+1]=temp;
                        }
                    }
                }
                break;

            case 4:

                // Exit from the listContacts() function
                return;

            default:
                // Display an error message for an invalid menu option
                printf("\nInvalid option!Try again\n\n");

                flag++;     // Change the flag so that the menu is displayed again
        }
        if(flag==1)
        {
            // Display the sorted contact list
            printf("\n--------------------------------------------------------------------------");
            printf("\n%-5s  %-25s %-15s %-30s\n", "INDEX", "NAME", "PHONE", "EMAIL ID");
            printf("--------------------------------------------------------------------------\n");

            for(i = 0; i < addressBook->contactCount; i++)
            {
                printf("%-5d %-20s %-15s %-30s\n",
                    i + 1,
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email);
            }
        }
    }while(flag!=1);        // Repeat the menu if the user enters an invalid choice 
}

/*===========================================================
                    INITIALIZE
===========================================================*/

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

/*===========================================================
                    CREATE CONTACT
===========================================================*/
//------------------------------------------------------------------------------
// Function Name : createContact()
// Description   : This function accepts the contact details from the user,
//                 validates the name, phone number, and email address,
//                 stores the validated contact in the address book,
//                 and displays a success message.
//------------------------------------------------------------------------------

void createContact(AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
    char name[50];
    char phone[20];
    char email[50];

    int i;

    // Check whether the address book has reached its maximum capacity.
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("\nAddress Book is Full.\n\n");
        return;
    }

    /*-------------------------------------------------------
                        NAME INPUT
    -------------------------------------------------------*/
    do
    {
        // Initialize the validation flag.
        flag = 1;

        // Read the contact name from the user
        printf("Enter the name : ");
        scanf(" %[^\n]",name);
        /*
        // Return to main menu.
        if(strcmp(name, "0") == 0)
        {
            return;
        }
        
        switch(name[0])
        {
            case '0':
                if(name[1] == '\0')
                {
                    return;
                }
                break;

            default:
                break;
        }
        */
        // Validate the entered name.
        if(!isValidName(name, addressBook))
        {
            flag++;
        }

        // Check whether the name already exists.
        // Check duplicate name.
        if(flag == 1)
        {
            // Compare the entered name with all existing contact names.
            for(i=0;i<addressBook->contactCount;i++)
            {
                // Check whether a matching name is found.
                if(strcasecmp(name,addressBook->contacts[i].name)==0)
                {
                    printf("\nName already exists.\n\n");
                    flag++;     // Reject the name.
                    break;      // Stop searching after finding a duplicate.
                }
            }
        }
    }while(flag!=1);       // Continue until a valid name is entered.

    /*-------------------------------------------------------
                        PHONE INPUT
    -------------------------------------------------------*/

    do
    {
        // Initialize the validation flag.
        flag = 1;

        // Read the phone number from the user
        printf("Enter the phone : ");
        scanf("%s",phone);

        /*
        // Return to main menu.
        if(strcmp(phone,"0")==0)
        {
            return;
        }
         */

        getchar();

         // Check whether the phone number is valid.
        if(!isValidPhone(phone,addressBook))
        {
            flag++;     // Reject invalid phone number.
        }
         if(flag == 1)
        {
            // Compare the entered name with all existing contact names.
            for(i=0;i<addressBook->contactCount;i++)
            {
                // Check whether a matching name is found.
                if(strcasecmp(phone,addressBook->contacts[i].phone)==0)
                {
                    printf("\nphone number already exists.\n\n");
                    flag++;     // Reject the name.
                    break;      // Stop searching after finding a duplicate.
                }
            }
        }

    }while(flag!=1);        // Continue until a valid phone number is entered.


    /*-------------------------------------------------------
                        EMAIL INPUT
    -------------------------------------------------------*/

    do
    {
        // Initialize the validation flag.
        flag = 1;

        // Read the email  from the user
        printf("Enter the email : ");
        scanf("%s",email);

        /*
        // Return to main menu.
        if(strcmp(email,"0")==0)
        {
            return;
        }
        */

        getchar();
        // Check whether the email address is valid.
        if(!isValidEmail(email,addressBook))
        {
            flag++;     // Reject invalid email address.
        }
         if(flag == 1)
        {
            // Compare the entered name with all existing contact names.
            for(i=0;i<addressBook->contactCount;i++)
            {
                // Check whether a matching name is found.
                if(strcasecmp(email,addressBook->contacts[i].email)==0)
                {
                    printf("\nemail id already exists.\n\n");
                    flag++;     // Reject the name.
                    break;      // Stop searching after finding a duplicate.
                }
            }
        }

    }while(flag!=1);        // Continue until a valid email address is entered.

    /*-------------------------------------------------------
                    STORE CONTACT DETAILS
    -------------------------------------------------------*/

    // Copy validated name into the address book.
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);

    // Copy validated phone number into the address book.
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);

    // Copy validated email into the address book.
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);

    // Increase the total number of contacts.
    addressBook->contactCount++;

    /*-------------------------------------------------------
                    LOADING ANIMATION
    -------------------------------------------------------*/
    // Creating contact animation
    // Spinner characters for the loading animation.
    char animation[] = "|/-\\";

    // Repeat the animation 20 times.
    for (int i = 0; i < 20; i++)
    {
        // Display the creating contact message with the rotating spinner.
        printf("\rCreating Contact... %c", animation[i % 4]);

        // Update the output immediately.
        fflush(stdout);

        // Create a small delay for the animation.
        for (int wait = 0xFFFFFF; wait--;);
    }

    // Clear the spinner and display the completion message.
    printf("\rCreating Contact... Done!      \n");
    printf("\n");
    printf("========================================\n");
    printf(" Contact Created Successfully\n");
    printf("========================================\n");
}

/*===========================================================
                    SEARCH CONTACT
===========================================================*/
//---------------------------------------------------------------------------------------------
// Function Name : searchContact
// Description   : SSearches contacts in the address book using Name, Phone Number, or Email.
// Arguments     : AddressBook *addressBook 
// Return Value  : None
//---------------------------------------------------------------------------------------------

void searchContact(AddressBook *addressBook)
{
    //declare varibles
    int option;
    int found;
    int i;

    char needle[50];
    //check whether addressbook is empty
    if(addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n\n");
        return;
    }

    do
    {
        flag = 1;       // Reset the validation flag.

        //Display the search contact menu
        printf("\n==============================");
        printf("\n      SEARCH CONTACT \n");
        printf("==============================\n");
        printf("1. Search by Name\n");
        printf("2. Search by Phone\n");
        printf("3. Search by Email\n");
        printf("4. Exit\n");

        //Read the choice from the user
        printf("\nEnter your choice :");
        // Check whether the entered option is valid.
        if(scanf("%d",&option)!=1)
        {
            // Clear invalid input from the buffer.
            while(getchar()!='\n');

            printf("\nInvalid option!Try Again\n\n");

            flag++;     // Mark the input as invalid.
            continue;
        }
        getchar();      // Remove the newline character from the input buffer.

        switch(option)
        {
            /*-------------------------------------------
                        SEARCH BY NAME
            -------------------------------------------*/

            case 1:
                do
                {
                    flag=1;     // Reset the validation flag.
                    found=0;    // Assume no contact is found.
                    size=0;     // Clear the previous search results.

                    // Read the name to search from the user
                    printf("\nSearch the name : ");
                    scanf(" %[^\n]",needle);

                    // Search for the matching name.
                    for(i=0;i<addressBook->contactCount;i++)
                    {
                        char *ch;
                        
                        // Find the entered text in the contact name.
                        ch=strcasestr(addressBook->contacts[i].name, needle);

                        // Save the matching contact index.
                        if(ch!=NULL)
                        {
                            position[size]=i;
                            size++;
                            found=1;
                        }
                    }
                    
                    // Display a message if no match is found.
                    if(found==0)
                    {
                        printf("\nNo matching contact found.\n\n");

                        flag++;     // Repeat the search.
                    }

                }while(flag!=1);

                break;

            /*-------------------------------------------
                        SEARCH BY PHONE
            -------------------------------------------*/

            case 2:

                do
                {
                    flag=1;     // Reset the validation flag.
                    found=0;    // Assume no contact is found.
                    size=0;     // Clear the previous search results.

                    // Read the phone number from the user
                    printf("\nEnter the phone number : ");
                    scanf("%s",needle);

                    // Search for the matching phone number.
                    for(i=0;i<addressBook->contactCount;i++)
                    {
                        char *ch;
                        // Find the entered phone number.
                        ch=strcasestr(addressBook->contacts[i].phone,needle);

                        // Save the matching contact index.
                        if(ch!=NULL)
                        {
                            position[size]=i;
                            size++;
                            found=1;
                        }
                    }
                     // Display a message if no match is found.
                    if(found==0)
                    {
                        printf("\nNo matching contact found.\n\n");
                        flag++;     // Repeat the search.
                    }
                }while(flag!=1);

                break;

            /*-------------------------------------------
                        SEARCH BY EMAIL
            -------------------------------------------*/

            case 3:
                do
                {
                    flag=1;     // Reset the validation flag.
                    found=0;    // Assume no contact is found.
                    size=0;     // Clear the previous search results.

                    // Read the email address from the user
                    printf("\nEnter the Email ID : ");
                    scanf("%s",needle);

                    // Search for the matching email.
                    for(i=0;i<addressBook->contactCount;i++)
                    {
                        char *ch;

                        // Find the entered email.
                        ch=strcasestr( addressBook->contacts[i].email, needle);

                        // Save the matching contact index.
                        if(ch!=NULL)
                        {
                            position[size]=i;
                            size++;
                            found=1;
                        }
                    }

                    // Display a message if no match is found.
                    if(found==0)
                    {
                        printf("\nNo matching contact found.\n\n");
                        flag++;     // Repeat the search.
                    }

                }while(flag!=1);
                break;

            // Exit the search function.
            case 4:
                return;

            default:

                printf("\nInvalid option.\n\n");
                flag++;     // Repeat the menu for an invalid option.
        }

        /*-----------------------------------------------
                DISPLAY MATCHING CONTACTS
        ------------------------------------------------*/

        // Display all matching contacts.
        if(flag == 1 && size > 0)
        {
            printf("\n--------------------------------------------------------------------------");
            printf("\n%-5s   %-20s %-15s %-30s\n", "INDEX", "NAME", "PHONE", "EMAIL ID");
            printf("--------------------------------------------------------------------------\n");

            for(i = 0; i < size; i++)
            {
                printf("%-5d %-20s %-15s %-30s\n",
                    i + 1,
                    addressBook->contacts[position[i]].name,
                    addressBook->contacts[position[i]].phone,
                    addressBook->contacts[position[i]].email);
            }
        }
    }while(flag!=1);
}
/*===========================================================
                    EDIT CONTACT
===========================================================*/
//--------------------------------------------------------------------------------------------
//Function Name : editContact
// Description   : Searches and edits a contact by Name, Phone Number, or Email.
// Arguments     : AddressBook *addressBook - Pointer to the address book.
// Return Value  : None
//---------------------------------------------------------------------------------------------

void editContact(AddressBook *addressBook)
{
    /* Define the logic for Editcontact */

    // Variable declarations
    int option;
    int index;
    int selected;
    int i;

    int found;

    char search[50];

    char newName[50];
    char newPhone[20];
    char newEmail[50];

    //Check whether the address book is empty.
    if(addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n\n");
        return;
    }
    // Repeat until the operation is completed.
    do
    {
        flag=1;     // Reset the validation flag.

        // Display the edit menu.
        printf("\n==============================");
        printf("\n        EDIT CONTACT \n");
        printf("==============================\n");
        printf("1. Edit by Name\n");
        printf("2. Edit by Phone\n");
        printf("3. Edit by Email\n");
        printf("4. Exit\n");

        // Get the user's choice.
        printf("\nEnter your choice : ");

        // Check whether the input is valid
        if(scanf("%d",&option)!=1)
        {
            while(getchar()!='\n');     // Clear invalid input.
            printf("\nInvalid option!Try again...\n\n");
            flag++;         // Mark validation as failed.
            continue;
        }
        getchar();      // Remove newline from input buffer.

        switch(option)
        {
            /*------------------------------------------
                        SEARCH USING NAME
            ------------------------------------------*/
            case 1:
                // Read the name to search from the user
                printf("\nEnter name to search : ");
                scanf(" %[^\n]",search);

                // Search matching names.
                for(i=0;i<addressBook->contactCount;i++)
                {
                    // Check whether the name matches.
                    if(strcasestr(addressBook->contacts[i].name, search)!=NULL)
                    {
                        position[size++]=i;     // Save matching contact position.
                        found=1;        // Mark contact as found.
                    }
                }
                break;

            /*------------------------------------------
                        SEARCH USING PHONE
            ------------------------------------------*/

            case 2:

                // Read the phone number from the user
                printf("\nEnter phone to search : ");
                scanf("%s",search);

                // search matching phone numbers.
                for(i=0;i<addressBook->contactCount;i++)
                {
                    //!= NULL → Check whether the string is found
                    // Check whether the phone number matches.
                    if(strcasestr(addressBook->contacts[i].phone,search)!=NULL)
                    {
                        position[size++]=i;         // Save matching contact position.
                        found=1;        // Mark contact as found
                    }
                }
                break;

            /*------------------------------------------
                        SEARCH USING EMAIL
            ------------------------------------------*/

            case 3:
                // Read the email from the user
                printf("\nEnter email to search : ");
                scanf("%s",search);

                // Search matching emails.
                for(i=0;i<addressBook->contactCount;i++)
                {
                    // Check whether the email matches.
                    if(strcasestr(addressBook->contacts[i].email,search)!=NULL)
                    {
                        position[size++]=i;      // Save matching contact position.
                        found=1;        // Mark contact as found.
                    }
                }
                break;

            // Exit the edit menu.
            case 4:

                return;

            //handle default option
            default:

                printf("\nInvalid option.\n\n");
                flag++;         // Repeat until valid input is entered.
                continue;
        }
        // Check whether any contact is found.
        if(found==0)
        {
            printf("\nNo matching contact found.\n\n");
            flag++;         // Repeat until valid input is entered.
            continue;
        }

        /*----------------------------------------------
                DISPLAY MATCHING CONTACTS
        ----------------------------------------------*/
        printf("\n--------------------------------------------------------------------------");
        printf("\n%-5s  %-20s %-15s %-30s\n", "Index", "Name", "Phone", "Email");
        printf("--------------------------------------------------------------------------\n");

        // Print matching contact details.
        for(i = 0; i < size; i++)
        {
            printf("%-5d %-20s %-15s %-30s\n",
                i + 1,
                addressBook->contacts[position[i]].name,
                addressBook->contacts[position[i]].phone,
                addressBook->contacts[position[i]].email);
        }
        /*----------------------------------------------
                    SELECT CONTACT
        ----------------------------------------------*/
        do
        {
            flag=1;     // Initialize the validation flag.

            // Read contact index.
            printf("\nEnter contact index : ");

            // Check whether the index is valid.
            if(scanf("%d",&index)!=1)
            {
                while(getchar()!='\n');     // Clear invalid input.

                printf("\nInvalid input!Try again...\n\n");
                flag++;         // Repeat until valid input is entered.
                continue;
            }

            getchar();      // Remove newline from input buffer.

            // Check index range.
            if(index<1 || index>size)
            {
                printf("\nInvalid index.\n\n");
                flag++;     // Repeat until valid input is entered.
            }

        }while(flag!=1);

        selected=position[index-1];     // Get the selected contact.

        /*----------------------------------------------
                    EDIT FIELD MENU
        ----------------------------------------------*/

        do
        {
            flag=1;     // Initialize the validation flag.

            printf("\n--------- EDIT FIELD ---------\n");

            printf("1. Edit Name\n");
            printf("2. Edit Phone\n");
            printf("3. Edit Email\n");
            printf("4. Cancel\n");

             // Read edit option from the user
            printf("Enter your choice : ");
            scanf("%d",&option);

            switch(option)
            {
                 /*---------------- NAME ----------------*/

                case 1:

                // Repeat until a valid name is entered.
                    do
                    {
                        
                        flag=1;     // Initialize the validation flag

                        // Read new name from the user
                        printf("Enter new name : ");
                        scanf(" %[^\n]",newName);

                        // Validate the new name.
                        if(!isValidName(newName,addressBook))
                        {
                            flag++;         // Repeat until valid input is entered.
                        }
                        // Check duplicate name.
                        if(flag==1)
                        {
                            for(i=0;i<addressBook->contactCount;i++)
                            {
                                //i != s elected is used to skip the currently selected contact while checking for duplicates, 
                                //...   so the contact is not compared with itself.
                                // Compare with existing names.
                                if(i!=selected && strcasecmp(newName,addressBook->contacts[i].name)==0)
                                {
                                    printf("\nName already exists.\n\n");

                                    flag++;         // Repeat until valid input is entered.
                                    break;
                                }
                            }
                        }
                        
                    }while(flag!=1);        // Continue until a valid name address is entered.

                     //  Update the name.
                    strcpy(addressBook->contacts[selected].name,newName);

                    break;

                /*---------------- PHONE ----------------*/

                case 2:

                 // Repeat until a valid phone number is entered.
                    do
                    {
                        flag=1;     // Initialize the validation flag.

                        // Read new phone number from the user
                        printf("Enter new phone : ");
                        scanf("%s",newPhone);

                        // Validate the phone number.
                        if(!isValidPhone(newPhone,addressBook))
                        {
                            flag++;     // Repeat until valid input is entered.
                        }
                        // Check duplicate phone number.
                        if(flag == 1)
                        {
                            for(i = 0; i < addressBook->contactCount; i++)
                            {
                                // Compare with existing phone numbers.
                                if(i != selected && strcmp(newPhone, addressBook->contacts[i].phone) == 0)
                                {
                                    printf("\nPhone number already exists.\n\n");

                                    flag++;     // Repeat until valid input is entered.
                                    break;
                                }
                            }
                        }
                    }while(flag!=1);        // Continue until a valid phone number is entered.

                    // Update the phone number.
                    strcpy(addressBook->contacts[selected].phone,newPhone);

                    break;

                /*---------------- EMAIL ----------------*/

                case 3:
                // Repeat until a valid email is entered.
                    do
                    {
                        flag=1;     // Initialize the validation flag.

                        // Read new email from the user
                        printf("Enter new email : ");
                        scanf("%s",newEmail);

                        // check whether Validate the email.
                        if(!isValidEmail(newEmail,addressBook))
                        {
                            flag++;         // Repeat until valid input is entered.
                        }

                        // Check duplicate email.
                        if(flag == 1)
                        {
                            for(i = 0; i < addressBook->contactCount; i++)
                            {
                                // Compare with existing email IDs.
                                if(i != selected && strcasecmp(newEmail, addressBook->contacts[i].email) == 0)
                                {
                                    printf("\nEmail ID already exists.\n\n");

                                    flag++;     // Repeat until valid input is entered.
                                    break;
                                }
                            }
                        }
                    }while(flag!=1);         // Continue until a valid email id is entered.

                    // Update the email.
                    strcpy(addressBook->contacts[selected].email,newEmail);

                    break;

                // Cancel editing.
                case 4:

                    return;

                // Handle invalid option.
                default:

                    printf("\nInvalid option.\n\n");
                    flag++;
            }

        }while(flag!=1);        // Continue until a valid email id is entered.

        /*----------------------------------------------
                    LOADING ANIMATION
        ----------------------------------------------*/
        // Spinner characters for the loading animation.
        char animation[] = "|/-\\";

        // Repeat the animation 20 times.
        for (int i = 0; i < 20; i++)
        {
            // Display the updating contact message with the rotating spinner.
            printf("\rUpdating Contact... %c", animation[i % 4]);

            // Update the output immediately.
            fflush(stdout);

            // Create a small delay for the animation.
            for (int wait = 0xFFFFFF; wait--;);
        }

        // Clear the spinner and display the completion message.
        printf("\rUpdating Contact... Done!      \n");

        printf("\n");
        printf("===================================================\n");
        printf("        Contact Updated Successfully\n");
        printf("===================================================\n");

    }while(flag!=1);
}
    /*===========================================================
                        DELETE CONTACT
    ===========================================================*/
//-----------------------------------------------------------------------------------------------
//Function Name : deleteContact
// Description   : Searches and deletes a contact from the address book using Name, Phone Number, or Email ID after user confirmation.
// Arguments     : AddressBook *addressBook- Pointer to the address book structure.
// Return Value  : None
//-----------------------------------------------------------------------------------------------
void deleteContact(AddressBook *addressBook)
{
    //Declare the variables
    int option;
    int index;
    int selected;


    int i;
    int found;

    char search[50];
    char confirm;

    // Check whether the address book is empty.
    if(addressBook->contactCount == 0)
    {
        printf("\nNo contacts available.\n\n");
        return;
    }

    do
    {
        flag=1;      // Reset the validation flag.

        // Display the delete menu.
        printf("\n==============================");
        printf("\n        DELETE CONTACT \n");
        printf("==============================\n");
        printf("1. Delete by Name\n");
        printf("2. Delete by Phone\n");
        printf("3. Delete by Email\n");
        printf("4. Exit\n");

        // Read the user's choice.
        printf("\nEnter your choice : ");

        // Check whether the entered option is valid.
        if(scanf("%d",&option)!=1)
        {
            while(getchar()!='\n');     // Clear invalid input from the buffer.
            printf("\nInvalid option!Try again...\n\n");
            flag++;      // Ask the user to enter the option again.
            continue;
        }
        getchar();       // Remove the newline character from the input buffer.

        size=0;         // Clear previous search results.
        found=0;        // Assume no contact is found.

        switch(option)
        {
            /*----------------------------------------
                        DELETE BY NAME
            ----------------------------------------*/
            case 1:

                // Read the name to search.
                printf("\nEnter name to search : ");
                scanf(" %[^\n]",search);
                // Search for matching names.
                for(i=0;i<addressBook->contactCount;i++)
                {
                    if(strcasestr(addressBook->contacts[i].name,search)!=NULL)
                    {
                        position[size]=i;       // Save the matching contact index.
                        size++;
                        found=1;                // Mark that a contact is found.
                    }
                }
                break;

            /*----------------------------------------
                        DELETE BY PHONE
            ----------------------------------------*/

            case 2:
                // Read the phone number to search.
                printf("\nEnter phone to search : ");
                scanf("%s",search);

                // Search for matching phone numbers.
                for(i=0;i<addressBook->contactCount;i++)
                {
                    if(strcasestr(addressBook->contacts[i].phone,search)!=NULL)
                    {
                        position[size++]=i;     // Save the matching contact index.
                        found=1;                // Mark that a contact is found.
                    }
                }
                break;

            /*----------------------------------------
                        DELETE BY EMAIL
            ----------------------------------------*/
            case 3:
                // Read the email to search from the user
                printf("\nEnter email to search : ");
                scanf("%s",search);
                 // Search for matching email address
                for(i=0;i<addressBook->contactCount;i++)
                {
                    if(strcasestr(addressBook->contacts[i].email,search)!=NULL)
                    {
                        position[size++]=i;      // Save the matching contact index.
                        found=1;                 // Mark that a contact is found.
                    }
                }
                break;
                // Exit the delete function.
            case 4:

                return;

            default:

                printf("\nInvalid option.\n\n");

                flag++;      // Ask the user to choose again.
                continue;

        }
        // Check whether any matching contact is found.
        if(found==0)
        {
            printf("\nNo matching contact found.\n\n");

            flag++;
            continue;

        }

        /*----------------------------------------
                DISPLAY MATCHING CONTACTS
        ----------------------------------------*/

        // Display all matching contacts.
        printf("\n--------------------------------------------------------------------------");
        printf("\n%-5s  %-20s %-15s %-30s\n", "Index", "Name", "Phone", "Email");
        printf("--------------------------------------------------------------------------\n");

        for(i = 0; i < size; i++)
        {
            printf("%-5d %-20s %-15s %-30s\n",
                i + 1,
                addressBook->contacts[position[i]].name,
                addressBook->contacts[position[i]].phone,
                addressBook->contacts[position[i]].email);
        }

        /*----------------------------------------
                SELECT CONTACT INDEX
        ----------------------------------------*/

        do
        {
            flag=1;     // Reset the validation flag.

            // Read the contact index.
            printf("\nEnter contact index : ");
            if(scanf("%d",&index)!=1)
            {
                while(getchar()!='\n');      // Clear invalid input.

                printf("\nInvalid input.\n\n");

                flag++;          // Ask the user to enter the index again.
                continue;
            }

            getchar();      // Remove the newline character.

            // Check whether the index is within range.
            if(index<1 || index>size)
            {
                printf("\nInvalid index.\n\n");
                flag++;     // Ask the user to enter a valid index.
            }

        }while(flag!=1);

        selected=position[index-1];         // Get the selected contact position.

        /*----------------------------------------
                DISPLAY SELECTED CONTACT
        ----------------------------------------*/

        // Display the selected contact details.
        printf("\nSelected Contact\n");

        printf("------------------------------\n");

        printf("Name  : %s\n",addressBook->contacts[selected].name);

        printf("Phone : %s\n",addressBook->contacts[selected].phone);

        printf("Email : %s\n",addressBook->contacts[selected].email);

        /*----------------------------------------
                DELETE CONFIRMATION
        ----------------------------------------*/

         // Ask the user for confirmation.
        printf("\nDo you want to delete this contact (Y/N): ");
        scanf(" %c",&confirm);

        // Delete the contact if the user confirms.
        if(confirm=='Y' || confirm=='y')
        {
            // Shift all contacts one position to the left.
            for(i=selected;i<addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i]=addressBook->contacts[i+1];
            }

            // Reduce the total number of contacts.
            addressBook->contactCount--;

             /*-------------------------------------------------------
                            LOADING ANIMATION
            -------------------------------------------------------*/
        // Spinner characters for the loading animation.
        char animation[] = "|/-\\";

        // Repeat the animation 20 times.
        for (int i = 0; i < 20; i++)
        {
            // Display the deleting contact message with the rotating spinner.
            printf("\rDeleting Contact... %c", animation[i % 4]);

            // Update the output immediately.
            fflush(stdout);

            // Create a small delay for the animation.
            for (int wait = 0xFFFFFF; wait--;);
        }

        // Clear the spinner and display the completion message.
        printf("\rDeleting Contact... Done!      \n");

            printf("\n");
            printf("====================================================\n");
            printf("        Contact Deleted Successfully.\n");
            printf("====================================================\n");
        }
        else
        {
            printf("\nDeletion Cancelled.\n\n");
        }

    }while(flag!=1);
}

/*===========================================================
                    SAVE AND EXIT
===========================================================*/

void saveAndExit(AddressBook *addressBook)
{
    // Save all contacts to the file.
    saveContactsToFile(addressBook);

    printf("\nContacts saved successfully.\n");

    printf("Thank you for using Address Book.\n\n");

    // Exit the program successfully.
    exit(EXIT_SUCCESS);
}
