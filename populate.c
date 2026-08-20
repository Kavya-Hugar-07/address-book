/*
   NAME        : Kavya Hugar
   BATCH NO    : 26005_207
   DATE        : 09-10-2026
   DESCRIPTION : Address Book is a C project that demonstrates the use of structures, file handling,
                 functions, arrays, and strings. It allows users to create, search, edit, delete,
                 and list contacts with proper input validation. The application stores contact
                 details such as name, phone number, and email address persistently in a CSV file.
*/

#include "contact.h"

// Dummy contact data — used only when populateAddressBook() is called (currently disabled in initialize())
static Contact dummyContacts[] = {
    {"John Doe", "1234567890", "john@example.com"},
    {"Alice Smith", "0987654321", "alice@example.com"},
    {"Bob Johnson", "1112223333", "bob@company.com"},
    {"Carol White", "4445556666", "carol@company.com"},
    {"David Brown", "7778889999", "david@example.com"},
    {"Eve Davis", "6665554444", "eve@example.com"},
    {"Frank Miller", "3334445555", "frank@example.com"},
    {"Grace Wilson", "2223334444", "grace@example.com"},
    {"Hannah Clark", "5556667777", "hannah@example.com"},
    {"Ian Lewis", "8889990000", "ian@example.com"}
};

/* -----------------------------------------------------------------------
 * populateAddressBook: Fills the address book with predefined dummy contacts.
 * Useful for testing without needing to manually enter data each run.
 * Currently disabled in initialize() — uncomment there to enable.
 * ----------------------------------------------------------------------- */
void populateAddressBook(AddressBook* addressBook)
{
    // Calculate the number of dummy contacts using sizeof division trick
    int numDummyContacts = sizeof(dummyContacts) / sizeof(dummyContacts[0]);

    // Copy each dummy contact into the address book, respecting the MAX_CONTACTS limit
    for (int i = 0; i < numDummyContacts && addressBook->contactCount < MAX_CONTACTS; ++i) {
        addressBook->contacts[addressBook->contactCount++] = dummyContacts[i]; // Add and increment count
    }
}