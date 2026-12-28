# Address Book

A menu driven contact manager in C. It uses structures, file handling and input validation, and keeps contacts in a CSV file.

## Features

- Create, search, edit and delete contacts
- List contacts sorted by name, phone or email
- Checks names, 10 digit phone numbers and emails, and blocks duplicates
- Saves to `contact.csv` when you choose Exit

## Project structure

```text
address-book/
├── main.c          Main menu
├── contact.c       Create, search, edit, delete, list and validation
├── contact.h       Contact and AddressBook structures
├── file.c          Load and save contact.csv
├── file.h          File function declarations
├── populate.c      Optional dummy contacts for testing
├── populate.h      Dummy data declaration
├── contacts.txt    Empty placeholder file
└── README.md
```

## Build and run

Needs Linux and GCC.

```bash
gcc -D_GNU_SOURCE main.c contact.c file.c populate.c -o address_book
./address_book
```

The first run prints `File not found` because `contact.csv` does not exist yet.

## Terminal preview

```text
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit
Enter your choice: 5

Contact count --------> 2
|-----------------------------------------------------------------|
|Sl.no       NAME               PHONE              EMAIL          |
|-----------------------------------------------------------------|
|1        Asha Rao             9000000001     asha@example.com    |
|2        Ravi Kumar           9000000002     ravi@example.com    |
|-----------------------------------------------------------------|
```

The contacts above are made up.

## Author

Kavya S Hugar
