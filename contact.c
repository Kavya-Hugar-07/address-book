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
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include<unistd.h>
#include <stdio_ext.h>        // For __fpurge() — used to flush the stdin buffer
#include "contact.h"
#include "file.h"
#include "populate.h"

// Forward declarations of static/local helper functions used within this file
int valid(const char *);                          // Validates phone number format
int namevalid(const char *);                      // Validates name format
int emailvalid(const char *);                     // Validates email format
int emailexist(AddressBook*,int);                 // Checks for duplicate email in address book
int phoneexist(AddressBook*,int);                 // Checks for duplicate phone in address book
void printcon(AddressBook *);                     // Prints all contacts in a table format
int ascend_name(const void *, const void *);      // Comparator: sort contacts by name (A-Z)
int ascend_phone(const void *, const void *);     // Comparator: sort contacts by phone (A-Z)
int ascend_email(const void *, const void *);     // Comparator: sort contacts by email (A-Z)

/* -----------------------------------------------------------------------
 * listContacts: Sorts and prints all contacts using the chosen criteria.
 * sortCriteria: 1=name, 2=phone, 3=email, 4=cancel
 * ----------------------------------------------------------------------- */
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria

    printf("\nContact count --------> %d\n",addressBook->contactCount); // Show total contact count

    switch(sortCriteria)
    {
        case 1: 
            // Sort contacts alphabetically by name using qsort and the ascend_name comparator
            qsort(addressBook->contacts,addressBook->contactCount,sizeof(Contact),ascend_name);
            printcon(addressBook);   // Display sorted list
            break;
        case 2:
            // Sort contacts alphabetically by phone number
            qsort(addressBook->contacts,addressBook->contactCount,sizeof(Contact),ascend_phone);
            printcon(addressBook);
            break;
        case 3:
            // Sort contacts alphabetically by email address
            qsort(addressBook->contacts,addressBook->contactCount,sizeof(Contact),ascend_email);
            printcon(addressBook);
            break;
        case 4: printf("Action cancelled!\n");
        return;
        default: printf("Invalid sort criteria!\n");
        return;
    }
    
}

/* Comparator for qsort: compares two contacts by name (ascending) */
int ascend_name(const void *a, const void *b)
{
    const Contact *c1 = a;
    const Contact *c2 = b;

    return strcmp(c1->name, c2->name);  // Negative = c1 before c2, positive = c2 before c1
}

/* Comparator for qsort: compares two contacts by phone number (ascending) */
int ascend_phone(const void *a, const void *b)
{
    const Contact *c1 = a;
    const Contact *c2 = b;

    return strcmp(c1->phone, c2->phone);
}

/* Comparator for qsort: compares two contacts by email address (ascending) */
int ascend_email(const void *a, const void *b)
{
    const Contact *c1 = a;
    const Contact *c2 = b;

    return strcmp(c1->email, c2->email);
}

/* -----------------------------------------------------------------------
 * initialize: Sets up the address book and loads existing data from file.
 * ----------------------------------------------------------------------- */
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;      // Reset contact count before loading from file
    //populateAddressBook(addressBook); // (Disabled) Populate with dummy data for testing
    loadContactsFromFile(addressBook);  // Load previously saved contacts from contact.csv
}

/* -----------------------------------------------------------------------
 * saveAndExit: Saves contacts to file and terminates the program.
 * ----------------------------------------------------------------------- */
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file before exit
    exit(EXIT_SUCCESS);              // Exit the program cleanly with status 0
}


/* -----------------------------------------------------------------------
 * createContact: Prompts the user to enter details and adds a new contact.
 * ----------------------------------------------------------------------- */
void createContact(AddressBook *addressBook)
{
    int x;
    
    // Point to the slot in the contacts array where the new contact will be stored
    Contact * c= &addressBook->contacts[addressBook->contactCount];
    printf("\nEnter the details\n");
    printf("------------------------------------------");

    //name entry
    {
        do{
        __fpurge(stdin);             // Flush the input buffer to discard leftover characters
        printf("\nEnter your name (Esc to exit): ");
        scanf("%[^\n]",c->name);     // Read a full line (including spaces) into name field
        x=namevalid(c->name);        // Validate the entered name
        if(x)
        {
            if(x==-1)
            {
                return;              // User pressed Escape (ASCII 27) — abort creation
            }
            continue;               // Validation failed — re-prompt the user
        }
        break;                      // Name is valid — exit the loop
        }while(1);  
    }

    // phone number 
    {
    
        do{
            __fpurge(stdin);         // Clear stdin before reading phone number
            printf("\nEnter 10 digit phone number(Esc to exit): ");
            scanf("%[^\n]",c->phone);
            x=valid(c->phone);       // Validate: must be 10 digits, start with 6-9, no letters/symbols
            if(x || phoneexist(addressBook,addressBook->contactCount)) // Also check for duplicate phone
            {
                if(x==-1)
                    return;          // Escape pressed — abort
                continue;           // Invalid or duplicate — re-prompt
            }
            break;                  // Phone is valid and unique — exit loop
        }while(1);  
    }

    //email id creation
    {
    
        do{
            __fpurge(stdin);         // Clear stdin before reading email
            printf("\nEnter your email id (Esc to exit): ");
            scanf("%[^\n]",c->email);
            x=emailvalid(c->email);  // Validate email format (must have exactly one @ and one .)
            if(x || emailexist(addressBook,addressBook->contactCount)) // Also check for duplicate email
            {
                if(x==-1)
                    return;          // Escape pressed — abort
                continue;           // Invalid or duplicate — re-prompt
            }
            break;                  // Email is valid and unique — exit loop
        }while(1);  
    }
    int i=0;
    printf("Saving.");
    while(i<6)
    {
        fflush(stdout);    // Flush output buffer so the dots appear progressively
        printf(".");
        sleep(1);          // Pause 1 second between each dot (simulates a save animation)
        i++;
    }
    addressBook->contactCount++;    // Increment contact count to register the new contact
}

/* -----------------------------------------------------------------------
 * searchContact: Searches contacts by name, phone, or email using a substring match.
 * Returns 0 if at least one match found, 1 otherwise (used by edit/delete).
 * ----------------------------------------------------------------------- */
int searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    printf("\nEnter the search criteria: \n1.By name\n2.By phone number\n3.By email\n4.Go back\n");
    int opt,count=0;
    char str[10];        // Buffer to hold the search keyword
    printf("Enter choice: ");
    scanf("%d",&opt);
    getchar();           // Consume the newline character left in the buffer after scanf
    switch(opt)
    {
        case 1:
            printf("\nSearch....: ");
            scanf("%[^\n]",str);     // Read search string (allows spaces)
            printf("|-----------------------------------------------------------------|\n");
            printf("|Sl.no       NAME               PHONE              EMAIL          |\n|-----------------------------------------------------------------|\n");
            for(int i=0; i<addressBook->contactCount; i++)
            {
                // Case-insensitive substring search in the name field
                if(strcasestr(addressBook->contacts[i].name, str) != NULL)
                {
                    count++;
                    printf("|%-8d %-20s %-14s %-20s|\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                }
            }
            if(count==0)
            {
                printf("\t\t  no contact found!\n");
                printf("|-----------------------------------------------------------------|\n");
                return 1;   // Signal that no match was found
            }
            printf("|-----------------------------------------------------------------|\n");
            break;
        case 2:
            count=0;
            printf("Search....: ");
            scanf("%[^\n]",str);
            printf("|-----------------------------------------------------------------|\n");
            printf("|Sl.no       NAME               PHONE              EMAIL          |\n|-----------------------------------------------------------------|\n");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                // Case-insensitive substring search in the phone field
                if(strcasestr(addressBook->contacts[i].phone,str)!=NULL)
                {
                    printf("|%-8d %-20s %-14s %-20s|\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                    count++;
                }
            }
            if(count==0)
            {
                printf("\t\t  no contact found!\n");
                printf("|-----------------------------------------------------------------|\n");
                return 1;
            }
            printf("|-----------------------------------------------------------------|\n");
            break;
        case 3:
        count=0;
            printf("Search....: ");
            scanf("%[^\n]",str);
            printf("|-----------------------------------------------------------------|\n");
            printf("|Sl.no\tNAME               PHONE              EMAIL|\n|-----------------------------------------------------------------|\n");
            for(int i=0;i<addressBook->contactCount;i++)
            {
                // Case-insensitive substring search in the email field
                if(strcasestr(addressBook->contacts[i].email,str)!=NULL)
                {   
                    count++;
                    printf("|%-8d %-20s %-14s %-20s|\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                }
            }
            if(count==0)
            {
                printf("\t\t  no contact found!\n");
                printf("|-----------------------------------------------------------------|\n");
                return 1;
            }
            printf("|-----------------------------------------------------------------|\n");
            break;
        case 4: printf("Action Cancelled!\n");
        return 1;
        default: printf("Invalid option!\n");
        return 1;
    }
    return 0;    // At least one matching contact was found
}

/* -----------------------------------------------------------------------
 * editContact: Searches for a contact, then lets the user update its fields.
 * ----------------------------------------------------------------------- */
void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    if(searchContact(addressBook))  // First search to display matching contacts; abort if none found
    {
        return;
    }
    printf("\nEnter the index value among shown contact you want to edit: ");
    int a;
    scanf("%d",&a); 
    a--;            // Convert 1-based user input to 0-based array index

    // --- Edit name field ---
    {
        do{
        __fpurge(stdin);
        printf("\nEnter the name: ");
        scanf("%19[^\n]",addressBook->contacts[a].name);   // Limit to 19 chars to avoid buffer overflow
        int x=namevalid(addressBook->contacts[a].name);
        if(x)
        {
            if(x==-1)
                return;      // Escape pressed — abort edit
            continue;
        }
        break;
        }while(1);  
    }

    // --- Edit phone field ---
    {
    
        do{
            __fpurge(stdin);
            printf("Enter the 10 digit phone number: ");
            scanf("%[^\n]",addressBook->contacts[a].phone);
            int x=valid(addressBook->contacts[a].phone);
            if(x || phoneexist(addressBook,a))  // Validate and check for duplicate (skip self with index a)
            {
                if(x==-1)
                    return;
                continue;
            }
            break;
        }while(1);  
    }

    //email id edit
    {
    
        do{
            __fpurge(stdin);
            printf("Enter the email id: ");
            scanf("%[^\n]",addressBook->contacts[a].email);
            int x=emailvalid(addressBook->contacts[a].email);
            if(x || emailexist(addressBook,a))  // Validate and check for duplicate (skip self with index a)
            {
                if(x==-1)
                    return;
                continue;
            }
            break;
        }while(1);  
    }
    printf("Conact details edited successfully!\n");  
}

/* -----------------------------------------------------------------------
 * deleteContact: Searches for a contact and removes it by shifting the array.
 * ----------------------------------------------------------------------- */
void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    if(searchContact(addressBook)==1)  // Display matching contacts; return if no match found
    {
        return;
    }
    printf("\nEnter the index value among shown contact you want to delete: ");
    int ind;
    scanf("%d",&ind); 
    ind--;    // Convert 1-based user input to 0-based array index

    // Shift all contacts after the deleted one to fill the gap (no gaps in the array)
    for(int i=ind;i<addressBook->contactCount-1;i++)
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];  // Overwrite deleted slot with next contact
    }
    addressBook->contactCount--;    // Decrement count to reflect the removed contact
    printf("\nContact deleted successfully!\n");
    printcon(addressBook);          // Display updated contact list after deletion

}

/* -----------------------------------------------------------------------
 * valid: Validates that a phone number is exactly 10 digits, starts with
 *        6-9, and contains no letters, punctuation, or spaces.
 * Returns: -1 if ESC pressed, 1 if invalid, 0 if valid
 * ----------------------------------------------------------------------- */
int valid(const char* str)
{
    if(str[0] == 27)    // ASCII 27 = Escape key — user wants to cancel
    {
        printf("Action Cancelled!\n");
        return -1;
    }
    else if(strlen(str)>10 || strlen(str)<10)   // Phone number must be exactly 10 digits
    {
        printf("Enter again! phone number must be 10 digits\n");
        return 1;
    }
    else if((str[0]<'6' || str[0]>'9'))   // Indian phone numbers must start with 6, 7, 8, or 9
    {
        printf("Enter again! contact number must start with number between 6 to 9\n");
        return 1;
    }
    int i=0;
    while(str[i]!='\0')     // Iterate through each character of the phone string
    {
        if(isalpha(str[i]))     // Reject any alphabetical characters
        {
            printf("Enter again! no alphabetical characters allowed\n");
            return 1;
        }
        else if(ispunct(str[i]))    // Reject special characters like -, +, (, )
        {
            printf("Enter again! no special characters allowed\n");
            return 1;
        }
        else if(isspace(str[i]))    // Reject any whitespace (spaces or tabs)
        {
            printf("Enter again! no blank spaces allowed\n");
            return 1;
        }
        i++;
    }
    return 0;   // All checks passed — phone number is valid
}  

/* -----------------------------------------------------------------------
 * namevalid: Validates that a name starts with a capital letter, is at
 *            least 3 chars, has no digits/punctuation/double spaces.
 * Returns: -1 if ESC, 1 if invalid, 0 if valid
 * ----------------------------------------------------------------------- */
int namevalid(const char *str)
{
    if(str[0] == 27)    // ASCII 27 = Escape key — cancel input
    {
        printf("Action Cancelled!\n");
        return -1;
    }
    else if(strlen(str)<3)  // Name must be at least 3 characters long
    {
        printf("Enter again! name must be atleast 3 characters\n");
        return 1;
    }
    else if(str[0]>='a' && str[0]<='z')    // First character must be uppercase (A-Z)
    {
        printf("First letter should be caps\n");
        return 1;
    }
    else if(str[0]==' ' || str[strlen(str)-1]==' ')  // Name cannot start or end with a space
    {
        printf("Enter again name should not start or end with space\n");
        return 1;
    }
    int i=0;
    while(str[i]!=0)    // Iterate through each character
    {
        if(isdigit(str[i]))     // Digits are not allowed in a name
        {
            printf("Enter again! no digits allowed\n");
            return 1;
        }
        else if(ispunct(str[i]))    // Special characters like !, @, # are not allowed
        {
            printf("No speial characters allowed\n");
            return 1;
        }
        else if(str[i]==' ' && str[i+1]==' ')   // Consecutive spaces (double space) not allowed
        {
            printf("Enter again no tab spaces allowed\n");
            return  1;
        }
        i++;
    }
    return 0;   // All checks passed — name is valid
}

/* -----------------------------------------------------------------------
 * emailvalid: Validates that the email has exactly one '@' and one '.', 
 *             is all lowercase, and the domain contains no digits.
 * Returns: -1 if ESC, 1 if invalid, 0 if valid
 * ----------------------------------------------------------------------- */
int emailvalid(const char *str)
{
    if(str[0] == 21)    // ASCII 21 = NAK (used here to detect cancel signal)
    {
        printf("Action Cancelled!\n");
        return -1;
    }
    else if(strlen(str)<6)  // Email must be at least 6 characters (e.g., a@b.cd)
    {
        printf("Enter again! name must be atleast 6 characters\n");
        return 1;
    }
    else if(str[0]=='@' || str[0]=='.'||str[strlen(str)-1]=='@'||str[strlen(str)-1]=='.')
    {
        // Email cannot start or end with '@' or '.'
        printf("Enter again\n");
        return 1;
    }
    int i=0,count1=0,count2=0,count3=0,at=0,dot=0;
    while(str[i]!=0)
    {
        if(str[i]=='@')
        {
            count1++;       // Count occurrences of '@'
            at=i;           //record @ index
        }
        else if(str[i]=='.')
        {
            count2++;       // Count occurrences of '.'
            dot=i;          // record . index
        }            
        else if(str[i]>='a' && str[i]<='z')
            count3++;       // Count lowercase letters
        i++;
    }
    if(at>dot)
    {
        printf("Incorrect order of @ and . in Email\n");
        return 1;
    }
    if(count1==1 && count2==1 && count3)   // Valid email must have exactly one '@', one '.', and some letters
    {
        i=0;
        while(str[i]!=0)
        {
            if(isupper(str[i]))     // Email must be all lowercase
            {
                printf("email should contain only lowercase\n");
                return 1;
            }
            else if(isblank(str[i]))    // No spaces allowed anywhere in the email
            {
                printf("Enter again! no spaces allowed\n");
                return 1;
            }
            else if(str[i]=='@')
            {
                int j=i;
                if(str[i+1]=='.')   // '@' cannot be immediately followed by '.' (e.g., user@.com is invalid)
                {
                    printf("Invlaid! Enter agian\n");
                    return 1;
                }
                while(str[j]!=0)
                {
                    if(isdigit(str[j]))     // Domain part (after @) must not contain digits
                    {
                        printf("Invalid! Enter again digits not allowed in domain name\n");
                        return 1;
                    }
                    j++;
                }
            }
            i++;
        }
        
    }
    else
    {
        // Email must have exactly one '@' and one '.' with at least one letter
        printf("Invalid! Enter agian too many @ or . characters\n");
        return 1;
    }
    return 0;   // All checks passed — email is valid
}

/* -----------------------------------------------------------------------
 * phoneexist: Checks if the phone number at index j already exists 
 *             in the address book (skip itself to allow editing).
 * Returns: 1 if duplicate found, 0 if unique
 * ----------------------------------------------------------------------- */
int phoneexist(AddressBook * addressBook,int j)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(i==j)
        {
            continue;   // Skip comparing contact with itself (important for edit mode)
        }
        if(strcmp(addressBook->contacts[j].phone,addressBook->contacts[i].phone)==0)
        {
            // Duplicate phone number detected
            printf("phone number already exist! enter differnet one\n");
            return 1;
        }
    }
    return 0;   // No duplicate found — phone is unique
}

/* -----------------------------------------------------------------------
 * emailexist: Checks if the email at index j already exists in the 
 *             address book (skip itself to allow editing).
 * Returns: 1 if duplicate found, 0 if unique
 * ----------------------------------------------------------------------- */
int emailexist(AddressBook * addressBook,int j)
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(i==j)
        {
            continue;   // Skip comparing contact with itself (important for edit mode)
        }
        if(strcmp(addressBook->contacts[j].email,addressBook->contacts[i].email)==0)
        {
            // Duplicate email detected
            printf("Email already exist! enter differnet one\n");
            return 1;
        }
    }
    return 0;   // No duplicate found — email is unique
}

/* -----------------------------------------------------------------------
 * printcon: Prints all contacts in a formatted table with serial numbers.
 * ----------------------------------------------------------------------- */
void printcon(AddressBook * addressBook)
{
    printf("|-----------------------------------------------------------------|\n");
    printf("|Sl.no       NAME               PHONE              EMAIL          |\n|-----------------------------------------------------------------|\n");
    // Loop through all contacts and print each row with aligned columns
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("|%-8d %-20s %-14s %-20s|\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);

    }
    printf("|-----------------------------------------------------------------|");
}
