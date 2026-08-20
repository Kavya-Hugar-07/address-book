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
#include "file.h"      // Include header for saveContactsToFile and loadContactsFromFile declarations

/* -----------------------------------------------------------------------
 * saveContactsToFile: Writes all contacts from the address book to
 *                     "contact.csv" in CSV format (overwriting existing data).
 * Format: first line = contact count, then one contact per line as name,phone,email
 * ----------------------------------------------------------------------- */
void saveContactsToFile(AddressBook *addressBook) 
{
    FILE *fp;
    fp=fopen("contact.csv","w");    // Open (or create) contact.csv in write mode; overwrites existing data
    fprintf(fp,"%d\n",addressBook->contactCount);   // Write total number of contacts as the first line
    for(int i=0;i<addressBook->contactCount;i++)
    {
        // Write each contact as a CSV row: name,phone,email
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    // Note: file is not explicitly closed — relies on process exit to flush/close
}

/* -----------------------------------------------------------------------
 * loadContactsFromFile: Reads contacts from "contact.csv" into the address book.
 * If the file doesn't exist, prints an error and returns without crashing.
 * ----------------------------------------------------------------------- */
void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fp;
    int ret;
    if((fp=fopen("contact.csv","r"))==NULL)  // Try to open the CSV file in read mode
    {
        fprintf(stderr,"File not found\n");  // Print error to stderr if file doesn't exist yet
        return;                              // Return safely — no contacts to load on first run
    }
    fscanf(fp,"%d ",&addressBook->contactCount);   // Read the number of saved contacts from the first line
    for(int i=0;i<addressBook->contactCount;i++)
    {
        // Read each contact's name, phone, and email separated by commas
        // %[^,] reads up to the next comma; %[^\n] reads to end of line
        fscanf(fp," %[^,],%[^,],%[^\n]",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
}
