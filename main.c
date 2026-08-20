/*
   NAME        : Kavya Hugar
   BATCH NO    : 26005_207
   DATE        : 09-10-2026
   DESCRIPTION : Address Book is a C project that demonstrates the use of structures, file handling,
                 functions, arrays, and strings. It allows users to create, search, edit, delete,
                 and list contacts with proper input validation. The application stores contact
                 details such as name, phone number, and email address persistently in a CSV file.
*/

#include <stdio.h>
#include "contact.h"   // Include custom header for AddressBook struct and function declarations

int main() {
    int choice;                    // Stores the user's menu selection
    AddressBook addressBook;       // Declare the main address book (holds all contacts)
    initialize(&addressBook);      // Load contacts from file and set contact count to 0

    do {
        // Display the main menu options to the user
        printf("\n");
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);      // Read the user's menu choice from stdin
        
        switch (choice) {
            case 1:
                createContact(&addressBook);    // Create a new contact and add it to the book
                break;
            case 2:
                searchContact(&addressBook);    // Search contacts by name, phone, or email
                break;
            case 3:
                editContact(&addressBook);      // Edit an existing contact's details
                break;
            case 4:
                deleteContact(&addressBook);    // Delete a contact from the address book
                break;
            case 5:
                // Sub-menu: let the user choose how to sort the contact list
                printf("\nSelect sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("4. Go back\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);               // Read the sort preference
                listContacts(&addressBook, sortChoice); // Display sorted contacts
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveContactsToFile(&addressBook);       // Persist all contacts to contact.csv before exit
                break;
            default:
                printf("Invalid choice. Please try again.\n"); // Handle invalid menu input
        }
    } while (choice != 6);    // Keep looping until the user chooses to exit (option 6)
    
       return 0;
}
