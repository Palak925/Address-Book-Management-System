# Address Book Management System in C

A console-based Address Book Management System developed using the C programming language. This project allows users to create, search, edit, delete, sort, and manage contacts with persistent storage using a CSV file.

## Features

- **Create Contact:** Add a new contact with name, phone number, and email.
- **Search Contact:** Search contacts using name, phone number, or email.
- **Edit Contact:** Update existing contact details.
- **Delete Contact:** Remove a contact from the address book.
- **List Contacts:** Display all saved contacts.
- **Sort Contacts:** Sort contacts by name, phone number, or email.
- **Save Contacts:** Store contact details in a CSV file.
- **Load Contacts:** Automatically load saved contacts when the program starts.
- **Input Validation:** Validate menu choices, 10-digit phone numbers, and basic email format.

## Technologies Used

- C Programming
- File Handling
- Structures
- Arrays
- Pointers
- String Handling
- CSV File Storage

## Project Structure

```text
Project1_AddressBook/
│
├── main.c
├── contact.c
├── contact.h
├── file.c
├── file.h
├── populate.c
├── populate.h
├── contacts.csv
└── README.md
```

## How to Compile and Run

Make sure GCC is installed on your system.

**1. Clone the repository**

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
```

**2. Open the project folder**

```bash
cd Project1_AddressBook
```

**3. Compile the project**

```bash
gcc main.c contact.c file.c populate.c -o AddressBook.exe
```

**4. Run the program (Windows)**

```powershell
.\AddressBook.exe
```

## Application Menu

```text
Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
```

## Data Storage

Contact details are stored in `contacts.csv` using comma-separated values.

The file stores the total number of contacts in the first line, followed by the contact details.

## Learning Outcomes

Through this project, I practised:

- Writing modular C programs using multiple source and header files.
- Working with structures and arrays.
- Implementing CRUD operations.
- Handling files using `fopen()`, `fscanf()`, `fprintf()`, and `fclose()`.
- Implementing sorting and searching logic.
- Applying basic input validation.

## Author

**Palak Thakkar**

Electronics and Telecommunication Engineering

