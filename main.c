/*
Name : Kavana G K
Reg No : 26018_214

Project Name : AddressBook
Start Date : 31/8/2026
End Date : 10/9/2026

Discription : The Address Book is a menu-driven application developed in C for managing
contact information such as name, phone number, and email address. It provides operations 
to create, search, edit, delete, and display contacts. The project uses structures, pointers,
string handling, modular programming, and file handling to store and retrieve contact information.

*/

#include <stdio.h>
#include "contact.h"

int main()
{
    int choice;
    AddressBook addressBook;

    // Initialize address book and load existing contacts from file
    initialize(&addressBook);

    do
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save and Exit\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        scanf(" %d", &choice);

        // Perform the operation selected by the user
        switch (choice)
        {
            case 1:
                createContact(&addressBook);
                break;

            case 2:
                searchContact(&addressBook);
                break;

            case 3:
                editContact(&addressBook);
                break;

            case 4:
                deleteContact(&addressBook);
                break;

            case 5:
                listContacts(&addressBook);
                break;

            case 6:
                printf("Saving ...\n");
                saveContactsToFile(&addressBook);
                printf("Exiting...\n");
                break;

            case 7:
                printf("Exiting the AddressBook...\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }

    // Keep displaying the menu until the user chooses Save & Exit or Exit
    } while (choice != 6 && choice != 7);

    return 0;
}

