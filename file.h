#ifndef FILE_H
#define FILE_H

// Prevent multiple inclusion of the same header file

#include "contact.h"

// Functions for sorting, saving and loading address book contacts
void contact_Swap(AddressBook *addressBook, int i, int j);
void sorting_Contact(AddressBook *addressBook, int choice);

void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif

