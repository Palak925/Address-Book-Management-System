#include <stdio.h>
#include<stdlib.h>
#include "contact.h"
#include<string.h>

int main() {
    int choice, sortChoice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:   
                 printf("\nSort Contacts By:\n");
                 printf("1. Name\n");
                printf("2. Phone Number\n");
                printf("3. Email\n");
                printf("Enter your choice: ");
                scanf("%d", &sortChoice);       
                listContacts(&addressBook,sortChoice);
                break;

            case 6:
                saveContactsToFile(&addressBook);
                
                break;
			case 7:
                printf("Exiting Address Book...\n");
                break; // Exit the program
               
             default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}
