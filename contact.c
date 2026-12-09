#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

/*
 * Display all contacts in the address book.
 * User can choose the field based on which contacts should be sorted.
 */
void listContacts(AddressBook *addressBook)
{ 
    // Check whether the address book contains any contacts
    if (addressBook->contactCount == 0)
    {
        printf("Address Book is Empty!...\n");
        return;
    }

    int choice;

    // Ask the user how the contacts should be sorted
    printf("\nHow do you want to sort contacts?\n");
    printf("1. Name\n2. Phone Number\n3. Email\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Validate the sorting choice
    if (choice < 1 || choice > 3)
    {
        printf("Invalid Input!...\n");
        return;
    }

    // Sort contacts according to the selected field
    // The actual sorting function is implemented in file.c
    sorting_Contact(addressBook, choice);

    // Display the contacts in table format
    printf("\n------------------------------- CONTACT LIST --------------------------\n");
    printf("%-20s %-15s %-30s\n","Name", "Phone", "Email");
    printf("--------------------------------------------------------------------------\n");

    // Traverse all contacts and print their details
    for (int i = 0;i < addressBook->contactCount;i++)
    {
        printf("%-20s %-15s %-30s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("--------------------------------------------------------------------------\n");
}


/*
 * Initialize the address book.
 * First, contacts are loaded from the file.
 * If the file does not contain contacts, dummy contacts are populated.
 */
void initialize(AddressBook *addressBook)
{
    // Initially set the number of contacts to zero
    addressBook->contactCount = 0;

    printf("Before loading: %d\n", addressBook->contactCount);

    // Load previously saved contacts from the file
    loadContactsFromFile(addressBook);

    printf("After loading: %d\n", addressBook->contactCount);

    // If the file has no contacts, populate dummy contacts
    if (addressBook->contactCount == 0)
    {
        printf("File has no contacts. Populating dummy contacts...\n");
        populateAddressBook(addressBook);
    }
}


/*
 * Save all contacts to the file and terminate the program.
 */
void saveAndExit(AddressBook *addressBook)
{
    // Save the current contacts into the file
    saveContactsToFile(addressBook);

    // Exit the program successfully
    exit(EXIT_SUCCESS);
}


/*
 * Validate the entered name.
 * Only alphabets and spaces are accepted.
 */
int validate_Name(char *name)
{
    int length=0;

    // Check every character of the name
    while(*name)
    {
        // Allow uppercase letters, lowercase letters and spaces
        if(*name>='A'&&*name<='Z'||*name>='a'&&*name<='z'||*name==' ')
        {
            length++;
            name++;
        }
        else
        {
            printf("Invalid name! Please enter characters only.\n");
            break;
        }
    }

    // Name is valid if all characters were checked and length is not zero
    if(*name=='\0'&&length!=0)
    {
        return 1;
    }

    return 0;
}


/*
 * Read and validate the name of a new contact.
 * The function keeps asking until a valid name is entered.
 */
void add_Name(AddressBook *addressBook)
{
    while(1)
    {
        printf("Enter the Name : ");

        // Read the complete name including spaces
        scanf(" %49[^\n]",addressBook->contacts[addressBook->contactCount].name);

        // Create a pointer to the entered name
        char *temp=addressBook->contacts[addressBook->contactCount].name;

        // Validate the entered name
        if(validate_Name(temp))
        {
            break;
        }
        else
        {
            printf("Please Enter valid Name\n");
        }
    }
}


/*
 * Check whether the entered phone number is unique.
 * Returns 0 if the phone number already exists.
 * Returns 1 if the phone number is unique.
 */
int is_unique_phone(char *phone,AddressBook *addressBook)
{
    // Compare the entered phone number with every existing phone number
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(phone,addressBook->contacts[i].phone)==0)
        {
            return 0;
        }
    }

    return 1;
}


/*
 * Validate the phone number.
 * The phone number must contain only digits and must have exactly 10 digits.
 */
int validate_Phoneno(char *Phone,AddressBook *addressBook)
{
    char *temp=Phone;
    int length=0;

    // Check every character of the phone number
    while(*temp)
    {
        // Accept only digits from 0 to 9
        if(*temp>='0'&&*temp<='9')
        {
            temp++;
            length++;
        }
        else
        {
            printf("Invalid phone number! Please enter digits only (0–9).\n");
            return 0;
        }
    }

    // Check whether the phone number contains exactly 10 digits
    if(length==10&&*temp=='\0')
    {
        return 1;
    }

    if(length!=10)
    {
        printf("Invalid phone_no length, \n");
    }

    return 0;
}


/*
 * Read and validate the phone number of a new contact.
 * The phone number must also be unique.
 */
void add_Phoneno(AddressBook *addressBook)
{
    while(1)
    {
        printf("Enter Phone No : ");

        // Read the phone number as a string
        scanf(" %14[^\n]",addressBook->contacts[addressBook->contactCount].phone);

        // Create a pointer to the entered phone number
        char *temp=addressBook->contacts[addressBook->contactCount].phone;

        // First validate the phone number
        if(validate_Phoneno(temp,addressBook))
        {
            // Then check whether the phone number already exists
            if(is_unique_phone(temp,addressBook))
            {
                break;
            }
            else
            {
                printf("This Phone no is already present\n");
            }
        }
        else
        {
            printf("Please Enter again\n");
        }
    }
}


/*
 * Check whether the entered email is unique.
 * Returns 0 if the email already exists.
 * Returns 1 if the email is unique.
 */
int is_unique_Email(char *Email,AddressBook *addressBook)
{
    // Compare the entered email with every existing email
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(Email,addressBook->contacts[i].email)==0)
        {
            return 0;
        }
    }

    return 1;
}


/*
 * Validate the email address according to the conditions used in this project.
 * Checks email length, @ symbol, username length and .com ending.
 */
int validate_Email(char *Email,AddressBook *addressBook)
{
    int is_at_present=0;
    char *temp=Email;
    int user_len=0;
    int email_len=0;

    // Traverse the complete email and count its length and @ symbols
    while(*temp)
    {
        if(*temp=='@')
        {
            is_at_present++;
        }

        email_len++;
        temp++;
    }

    // Find the length of the username part before '@'
    char *user=Email;

    while(*user!='@'&&is_at_present)
    {
        user_len++;
        user++;
    }

    // Check all required email conditions
    if(email_len>=13&&*(temp-1)=='m'&&*(temp-2)=='o'&&*(temp-3)=='c'&&*(temp-4)=='.'
      &&is_at_present==1&&user_len>=5)
    {
        return 1;
    }
    else
    {   
        // Display the appropriate validation message
        if(user_len<5)
        {
            printf("Invalid email address! The username part must have a valid length >=5. \n");
        }

        if(email_len<13)
        {
            printf("Invalid email length! It must be at least 13 characters. \n");
        }

        if(is_at_present==0)
        {
            printf("Standard email should contain @ character.\n");
        }

        return 0;
    }
}


/*
 * Read and validate the email address of a new contact.
 * The email address must also be unique.
 */
void add_Email(AddressBook *addressBook)
{
    while(1)
    {
        printf("Enter Email Id : ");

        // Read the complete email address
        scanf(" %49[^\n]",addressBook->contacts[addressBook->contactCount].email);

        // Create a pointer to the entered email
        char *temp=addressBook->contacts[addressBook->contactCount].email;

        // Validate the email format
        if(validate_Email(temp,addressBook))
        {
            // Check whether the email already exists
            if(is_unique_Email(temp,addressBook))
            {
                break;
            }
            else
            {
                printf("This email id is already present \n");
            }
        }
        else
        {
            printf("Please Enter Again\n");
        }
    }
}


/*
 * Create a new contact.
 * Name, phone number and email are collected separately.
 */
void createContact(AddressBook *addressBook)
{
    // Check whether the maximum contact limit has been reached
    if(addressBook->contactCount==MAX_CONTACTS)
    {
        printf("Contact List is Full");
        return;
    }

    // Get and validate contact details
    add_Name(addressBook);
    add_Phoneno(addressBook);
    add_Email(addressBook);

    // Increase the contact count after successfully creating the contact
    addressBook->contactCount++;  
}


/*
 * Search contacts based on name, phone number or email.
 */
void searchContact(AddressBook *addressBook) 
{
    int choice;

    // Ask the user which field should be searched
    printf("What do you wanna search :\n");
    printf("1.Name\n2.Phone Number\n3.Email\n");
    printf("Enter your choice : ");
    scanf("%d",&choice);

    // Validate search choice
    if(choice<1 || choice>3)
    {
        printf("Invalid Input!...");
        return;
    }

    char input[50];

    // Keep asking until valid search input is entered
    while(1)
    {
        printf("Please Enter the Input : ");

        // Read the complete input including spaces
        scanf(" %[^\n]",input);

        int is_valid=0;

        // Validate the input according to the selected search field
        switch(choice)
        {
            case 1:
                is_valid=validate_Name(input);

                if(is_valid==0)
                {
                    printf("You Entered invalid Name, Enter Again\n");
                }
                break;

            case 2:
                is_valid=validate_Phoneno(input,addressBook);

                if(is_valid==0)
                {
                    printf("You Entered invalid Phone No, Enter Again\n ");
                }
                break;

            case 3:
                is_valid=validate_Email(input,addressBook);

                if(is_valid==0)
                {
                    printf("You Entered invalid Email Id, Enter Again\n");
                }
                break;
        }

        // Exit the loop when valid input is received
        if(is_valid)
        {
            break;
        }
    }

    int count=0;
    int n=1;

    // Search through all contacts
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        // Check whether the input is present in the selected field
        if(choice == 1 && strstr(addressBook->contacts[i].name, input) != NULL ||
           choice == 2 && strstr(addressBook->contacts[i].phone, input) != NULL||
           choice == 3 && strstr(addressBook->contacts[i].email, input) != NULL)
        {   
            // Display every matching contact
            printf("%d. %s  %s  %s\n",
                   n++,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            count++;
        }
    }

    // Display message if no contact matched the search input
    if(count==0)
    {
        printf("No contacts found !...");
        return;
    }
}


/*
 * Find all contacts matching the search input.
 * The actual indexes of matching contacts are stored in match_ind[].
 */
int matched_Contact(AddressBook *addressBook, char* input, int *match_ind[], int *choice)
{
    int count=0;

    // Traverse all contacts
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        // Check the selected field for a matching substring
        if(*choice == 1 && strstr(addressBook->contacts[i].name, input) != NULL ||
           *choice == 2 && strstr(addressBook->contacts[i].phone, input) != NULL||
           *choice == 3 && strstr(addressBook->contacts[i].email, input) != NULL)
        {   
            // Store the actual contact index
            match_ind[count] = i;
            count++;
        }
    }

    // Return the total number of matching contacts
    return count;
}


/*
 * Search contacts and store the indexes of all matching contacts.
 * This function is used by both edit and delete operations.
 */
int searchContact_edit_delete(AddressBook *addressBook, int *match_ind[]) 
{
    int choice;

    // Ask the user which field should be searched
    printf("What do you wanna search :\n");
    printf("1.Name\n2.Phone Number\n3.Email\n");
    printf("Enter your choice : ");
    scanf("%d",&choice);

    // Validate search choice
    if(choice<1 || choice>3)
    {
        printf("Invalid Input!...");
        return 0;
    }

    char input[50];

    // Keep asking until valid input is entered
    while(1)
    {
        printf("Please Enter the Input : ");

        // Read the complete search input
        scanf(" %[^\n]",input);

        int is_valid=0;

        // Validate input according to the selected search option
        switch(choice)
        {
            case 1:
                is_valid=validate_Name(input);

                if(is_valid==0)
                {
                    printf("You Entered invalid Name, Enter Again\n");
                }
                break;

            case 2:
                is_valid=validate_Phoneno(input,addressBook);

                if(is_valid==0)
                {
                    printf("You Entered invalid Phone No, Enter Again\n ");
                }
                break;

            case 3:
                is_valid=validate_Email(input,addressBook);

                if(is_valid==0)
                {
                    printf("You Entered invalid Email Id, Enter Again\n");
                }
                break;
        }

        // Continue until valid input is entered
        if(is_valid)
        {
            break;
        }
    }

    // Find all matching contacts and store their indexes
    int count=matched_Contact(addressBook, input, match_ind, choice);

    // If no contacts match the search
    if(count==0)
    {
        printf("No contacts found !...");
        return 0;
    }
    else
    {
        printf("\nMatched Contacts are :\n");
        printf("-----------------------------------------------\n");

        // Display all matching contacts
        for(int i = 0; i < count; i++)
        {
            // Get the actual index of the matching contact
            int index = match_ind[i];

            printf("%d. %s  %s  %s\n",
                   i + 1,
                   addressBook->contacts[index].name,
                   addressBook->contacts[index].phone,
                   addressBook->contacts[index].email);
        }

        printf("-----------------------------------------------\n");
    }

    // Return number of matching contacts
    return count;
}


/*
 * Delete a selected contact from the address book.
 */
void deleteContact(AddressBook *addressBook)
{
    // Array used to store indexes of all matching contacts
    int store_match_ind[MAX_CONTACTS];

    // Search for matching contacts
    int count = searchContact_edit_delete(addressBook, store_match_ind);

    // Return if no matching contacts were found
    if(count == 0)
    {
        return;
    }

    int select;

    // Ask the user which matching contact should be deleted
    printf("Which contact do you want to delete? ");
    scanf("%d", &select);

    // Validate the selected matching contact number
    if(select < 1 || select > count)
    {
        printf("Invalid Input!\n");
        return;
    }

    /* Get actual index */
    int index = store_match_ind[select - 1];

    // Display the contact selected for deletion
    printf("\nYou selected:\n");
    printf("Name  : %s\n", addressBook->contacts[index].name);
    printf("Phone : %s\n", addressBook->contacts[index].phone);
    printf("Email : %s\n", addressBook->contacts[index].email);

    // Shift all contacts after the deleted contact one position to the left
    for(int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    // Decrease the total number of contacts
    addressBook->contactCount--;

    printf("\nContact deleted successfully!\n");
}


/*
 * ind refers to the current contact index in editContact.
 * phone/email are the new values entered by the user.
 */


/*
 * Check whether a new phone number is unique while editing.
 * The current contact itself is excluded from the comparison.
 */
int is_unique_phone_edit(char *phone, AddressBook *addressBook,int ind)
{
    // Compare the new phone number with all existing phone numbers
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        // Skip the current contact being edited
        if (i != ind && strcmp(phone, addressBook->contacts[i].phone) == 0)
        {
            return 0;
        }
    }

    return 1;
}


/*
 * Check whether a new email is unique while editing.
 * The current contact itself is excluded from the comparison.
 */
int is_unique_Email_edit(char *email,AddressBook *addressBook,int ind)
{
    // Compare the new email with all existing emails
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        // Skip the current contact being edited
        if (i != ind && strcmp(email, addressBook->contacts[i].email) == 0)
        {
            return 0;
        }
    }

    return 1;
}


/*
 * Edit an existing contact.
 * First find the contact, then allow the user to modify
 * name, phone number or email.
 */
void editContact(AddressBook *addressBook)
{
    // Store indexes of all contacts matching the search
    int match_ind[MAX_CONTACTS];

    // Search for matching contacts
    int count = searchContact_edit_delete(addressBook, match_ind);

    // Return if no matching contacts are found
    if(count == 0)
    {
        return;
    }

    int select;

    // Ask the user to select one contact from the matching contacts
    printf("\nWhich contact do you want to edit? ");
    scanf("%d", &select);

    // Validate the selected contact number
    if(select < 1 || select > count)
    {
        printf("Invalid Input!\n");
        return;
    }

    int choice;

    // Ask which field of the selected contact should be edited
    printf("\nWhat do you want to edit?\n");
    printf("1. Name\n");
    printf("2. Phone No\n");
    printf("3. Email Id\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Keep asking until valid and unique data is entered
    while(1)
    {
        int is_valid=0;
        int is_unique=1;

        switch(choice)
        {
            case 1:
                // Read the new name
                printf("Enter new name: ");
                char name[50];
                scanf(" %49[^\n]", name);

                // Validate the new name
                is_valid=validate_Name(name);

                if(is_valid)
                {
                    // Copy the new name into the selected contact
                    strcpy(addressBook->contacts[match_ind[select - 1]].name,name);
                }
                else
                {
                    printf("Invalid Name \n");
                }
                break;  

            case 2:
                // Read the new phone number
                printf("Enter new phone number: ");
                char phone[20];
                scanf(" %14[^\n]",phone);

                // Validate the new phone number
                is_valid=validate_Phoneno(phone,addressBook);

                if(is_valid)
                {
                    // Check whether the new phone number is unique
                    is_unique = is_unique_phone_edit(phone, addressBook, match_ind[select - 1]);

                    if(is_unique)
                    {
                        // Copy the new phone number into the selected contact
                        strcpy(addressBook->contacts[match_ind[select - 1]].phone, phone);
                    }
                    else
                    {
                        printf("This phone number is already present.\n");
                    }
                }
                else
                {
                    printf("Invalid Phone no, \n");
                }
                break;

            case 3:
                // Read the new email address
                printf("Enter new email: ");
                char email[50];
                scanf(" %49[^\n]",email);

                // Validate the new email
                is_valid=validate_Email(email,addressBook);

                if(is_valid)
                {
                    // Check whether the new email is unique
                    is_unique=is_unique_Email_edit(email,addressBook,match_ind[select - 1]);

                    if(is_unique)
                    {
                        // Copy the new email into the selected contact
                        strcpy(addressBook->contacts[match_ind[select - 1]].email,email);
                    }
                    else
                    {
                        printf("This Email Id already present, \n");
                    }
                }
                else
                {
                    printf("Invalid Email id, \n");
                }
                break;

            default:
                // Handle an invalid edit option
                printf("Invalid Input!\n");
                return;
        }

        // Exit when the entered value is valid and unique
        if(is_valid && is_unique)
        {
            break;
        } 

        printf("Please Enter again,\n");
    }

    printf("\nSuccessfully Updated!\n");
}

