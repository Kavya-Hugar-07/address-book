/*
   NAME        : Kavya Hugar
   BATCH NO    : 26005_207
   DATE        : 09-10-2026
   DESCRIPTION : Address Book is a C project that demonstrates the use of structures, file handling,
                 functions, arrays, and strings. It allows users to create, search, edit, delete,
                 and list contacts with proper input validation. The application stores contact
                 details such as name, phone number, and email address persistently in a CSV file.
*/

#ifndef CONTACT_H    // Include guard: prevents this header from being included more than once
#define CONTACT_H

#define MAX_CONTACTS 100    // Maximum number of contacts the address book can hold

// Structure representing a single contact with name, phone, and email fields
typedef struct {
    char name[50];     // Contact's full name (max 49 chars + null terminator)
    char phone[20];    // Contact's phone number (stored as string to preserve leading zeros)
    char email[50];    // Contact's email address (max 49 chars + null terminator)
} Contact;

// Structure representing the entire address book (array of contacts + count)
typedef struct {
    Contact contacts[MAX_CONTACTS];  // Fixed-size array of Contact structs
    int contactCount;                // Tracks the current number of contacts stored
} AddressBook;

// Function declarations (prototypes) for all address book operations
void createContact(AddressBook *);                          // Add a new contact
int searchContact(AddressBook *addressBook);                // Search contacts; returns 0 if found, 1 otherwise
void editContact(AddressBook *addressBook);                 // Edit an existing contact
void deleteContact(AddressBook *addressBook);               // Remove a contact
void listContacts(AddressBook *addressBook, int sortCriteria); // List all contacts with sorting
void initialize(AddressBook *addressBook);                  // Initialize address book and load from file
void saveContactsToFile(AddressBook *AddressBook);          // Persist contacts to CSV file

#endif  // End of CONTACT_H include guard
