#include <stdio.h>
#include <string.h>
#include "file.h"


void contact_Swap(AddressBook* addressbook, int i, int j)
{
    // Swap two complete Contact structures using a temporary variable
    Contact temp = addressbook->contacts[i];
    addressbook->contacts[i] = addressbook->contacts[j];
    addressbook->contacts[j] = temp;
}


void sorting_Contact(AddressBook *addressBook, int choice)
{
    // Compare each contact with the contacts after it and arrange in ascending order
    for(int i=0;i<addressBook->contactCount-1;i++)
    {
        for(int j=i+1;j<addressBook->contactCount;j++)
        {
            int cmpstr=0;

            // Select the contact field based on user's sorting choice
            switch(choice)
            {
                case 1: 
                    cmpstr=strcmp(addressBook->contacts[i].name,
                                  addressBook->contacts[j].name);
                    break;

                case 2: 
                    cmpstr=strcmp(addressBook->contacts[i].phone,
                                  addressBook->contacts[j].phone);
                    break;

                case 3: 
                    cmpstr=strcmp(addressBook->contacts[i].email,
                                  addressBook->contacts[j].email);
                    break;
            }

            // If first string comes after second, swap the contacts
            if(cmpstr>0)
            {
                contact_Swap(addressBook,i,j);
            }
        }
    }
}


void saveContactsToFile(AddressBook *addressBook)
{
    // "w" opens the file for writing and overwrites existing contents
    FILE *fp = fopen("contacts.txt", "w");

    if(fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("How do you wanted to save contacts into File...\n");
    printf("1.Name\n2.Phone no\n3.Email\n");

    int choice;
    printf("Enter the choice : ");
    scanf("%d",&choice);

    // Sort contacts before saving them to the file
    sorting_Contact(addressBook,choice);

    // Write address book information and contacts into the file
    fprintf(fp,"-----------------------ADDRESS BOOK--------------------------\n");
    fprintf(fp,"Total Contacts : #%d#\n",addressBook->contactCount);
    fprintf(fp,"-----------------------Contact List--------------------------\n");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        printf("Writing: %s, %s, %s\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);

        // Store each contact in CSV format: name,phone,email
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);
    printf("Contacts saved successfully!\n");
}


void loadContactsFromFile(AddressBook *addressBook)
{
    // Open the contacts file in read mode
    FILE *fp=fopen("contacts.txt","r");

    if(fp == NULL)
    {
        printf("No contacts file found.\n");
        return;
    }

    char ch;

    // Skip the first three header lines before reading contact data
    int n=3;

    while(n)
    {
        while((ch=fgetc(fp))!='\n');
        n--;
    }

    /*
     * Read name, phone and email separated by commas.
     * Continue until MAX_CONTACTS is reached or fscanf() cannot
     * successfully read all three fields.
     */
    while(addressBook->contactCount<MAX_CONTACTS &&
          fscanf(fp, " %49[^,],%19[^,],%49[^\n]",
                 addressBook->contacts[addressBook->contactCount].name,
                 addressBook->contacts[addressBook->contactCount].phone,
                 addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        // Move to the next contact position after successful reading
        addressBook->contactCount++;
    }

    fclose(fp);

    printf("%d contacts loaded successfully.\n",addressBook->contactCount);   
}

