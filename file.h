/*
   NAME        : Kavya Hugar
   BATCH NO    : 26005_207
   DATE        : 09-10-2026
   DESCRIPTION : Address Book is a C project that demonstrates the use of structures, file handling,
                 functions, arrays, and strings. It allows users to create, search, edit, delete,
                 and list contacts with proper input validation. The application stores contact
                 details such as name, phone number, and email address persistently in a CSV file.
*/

#ifndef FILE_H    // Include guard: prevents duplicate inclusion of this header
#define FILE_H

#include "contact.h"  // Required for AddressBook type used in function signatures

// Saves all contacts in the address book to "contact.csv" (overwrites the file)
void saveContactsToFile(AddressBook *addressBook);

// Loads contacts from "contact.csv" into the address book on program startup
void loadContactsFromFile(AddressBook *addressBook);

#endif  // End of FILE_H include guard
