#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"
#include <ctype.h>

void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    Contact temp;

    // Bubble Sort
    for(int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            int result = 0;

            if(sortCriteria == 1)
            {
                result = strcmp(addressBook->contacts[j].name,
                                addressBook->contacts[j+1].name);
            }
            else if(sortCriteria == 2)
            {
                result = strcmp(addressBook->contacts[j].phone,
                                addressBook->contacts[j+1].phone);
            }
            else if(sortCriteria == 3)
            {
                result = strcmp(addressBook->contacts[j].email,
                                addressBook->contacts[j+1].email);
            }
            else
            {
                printf("Invalid sorting choice!\n");
                return;
            }

            if(result > 0)
            {
                temp = addressBook->contacts[j];

                addressBook->contacts[j] =
                    addressBook->contacts[j+1];

                addressBook->contacts[j+1] = temp;
            }
        }
    }
            printf("Name\t\tPhone\t\tEmail_id\n");

   
    for(int i=0; i<addressBook->contactCount;i++)
     { printf("%s\t%s\t%s\n",
        addressBook->contacts[i].name,
         addressBook->contacts[i].phone ,
        addressBook->contacts[i].email);
     }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;

    loadContactsFromFile(addressBook);

    if(addressBook->contactCount == 0)
    {
        populateAddressBook(addressBook);
    }
}

int isValidPhone(char *phone)
{
    if(strlen(phone) != 10)
        return 0;

    for(int i = 0; phone[i] != '\0'; i++)
    {
        if(!isdigit((unsigned char)phone[i]))
            return 0;
    }

    return 1;
}


int isValidEmail(char *email)
{
    if(strchr(email, '@') == NULL)
    {
        return 0;
    }

    if(strchr(email, '.') == NULL)
    {
        return 0;
    }

    return 1;
}


	void createContact(AddressBook *addressBook)
{
    if(addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address Book is full!\n");
        return;
    }

    int index = addressBook->contactCount;

    printf("Enter Name: ");
    scanf(" %49[^\n]", addressBook->contacts[index].name);

   do
{
    printf("Enter Phone Number (10 digits): ");
    scanf("%19s", addressBook->contacts[index].phone);

    if(!isValidPhone(addressBook->contacts[index].phone))
    {
        printf("Invalid phone number! Enter exactly 10 digits.\n");
    }

} while(!isValidPhone(addressBook->contacts[index].phone));

   do
{
    printf("Enter Email: ");
    scanf("%49s", addressBook->contacts[index].email);

    if(!isValidEmail(addressBook->contacts[index].email))
    {
        printf("Invalid email! Try again.\n");
    }

} while(!isValidEmail(addressBook->contacts[index].email));

    addressBook->contactCount++;

    printf("Contact created successfully!\n");
}
    

int containsIgnoreCase(char *str, char *search)
{
    int i, j;

    for(i = 0; str[i] != '\0'; i++)
    {
        for(j = 0; search[j] != '\0' && str[i+j] != '\0'; j++)
        {
            if(tolower((unsigned char)str[i+j]) !=
               tolower((unsigned char)search[j]))
            {
                break;
            }
        }

        if(search[j] == '\0')
        {
            return 1;
        }
    }

    return 0;
}



int searchContact(AddressBook *addressBook)
{
    int choice;
    int found = 0;
    char search[50];

    printf("\nSearch Contact:\n");
    printf("1. Search by name\n");
    printf("2. Search by phone number\n");
    printf("3. Search by email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    if(choice < 1 || choice > 3)
    {
        printf("Invalid choice!\n");
        return 0;
    }

    printf("Enter the data to search: ");
    scanf(" %49[^\n]", search);

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        int match = 0;

        if(choice == 1 &&
           containsIgnoreCase(addressBook->contacts[i].name, search))
        {
            match = 1;
        }
        else if(choice == 2 &&
                containsIgnoreCase(addressBook->contacts[i].phone, search))
        {
            match = 1;
        }
        else if(choice == 3 &&
                containsIgnoreCase(addressBook->contacts[i].email, search))
        {
            match = 1;
        }

        if(match == 1)
        {
            found = 1;

            printf("\nContact Found!\n");
            printf("Index: %d\n", i);
            printf("Name: %s\n", addressBook->contacts[i].name);
            printf("Phone: %s\n", addressBook->contacts[i].phone);
            printf("Email: %s\n", addressBook->contacts[i].email);
        }
    }

    if(found == 1)
    {
        return 1;
    }

    printf("\nContact not found!\n");
    return 0;
}


void editContact(AddressBook *addressBook)
{
    int ret;
    int index;
    int choice;

    // Call searchContact and collect return value
    ret = searchContact(addressBook);

    // Check whether contact is found
    if(ret == 0)
    {
        printf("Contact not found. Cannot edit.\n");
        return;
    }

    // Ask user to enter the index
    printf("\nEnter the index you want to edit: ");
    scanf("%d", &index);

    if(index < 0 || index >= addressBook->contactCount)
    {
        printf("Invalid index!\n");
        return;
    }

    // Print edit menu
    printf("\nEdit Contact:\n");
    printf("1. Edit name\n");
    printf("2. Edit phone number\n");
    printf("3. Edit email\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            printf("Enter new name: ");
            scanf(" %49[^\n]", addressBook->contacts[index].name);
            break;

        case 2:
            printf("Enter new phone number: ");
            scanf("%19s", addressBook->contacts[index].phone);
            break;

        case 3:
            printf("Enter new email: ");
            scanf("%49s", addressBook->contacts[index].email);
            break;

        default:
            printf("Invalid choice!\n");
            return;
    }

    printf("\nContact edited successfully!\n");
}

void deleteContact(AddressBook *addressBook)
{
    int ret;
    int index;
    char confirm;

    // Call searchContact and collect return value
    ret = searchContact(addressBook);

    // Check whether contact is found
    if(ret == 0)
    {
        printf("Contact not found. Cannot delete.\n");
        return;
    }

    // Ask user to enter index
    printf("\nEnter the index you want to delete: ");
    scanf("%d", &index);

    if(index < 0 || index >= addressBook->contactCount)
    {
        printf("Invalid index!\n");
        return;
    }

    // Ask for confirmation
    printf("Are you sure you want to delete contact at index %d? (y/n): ", index);
    scanf(" %c", &confirm);

    if(confirm == 'y' || confirm == 'Y')
    {
        // Shift contacts
        for(int i = index; i < addressBook->contactCount - 1; i++)
        {
            addressBook->contacts[i] = addressBook->contacts[i+1];
        }

        // Decrease contact count
        addressBook->contactCount--;

        printf("Contact deleted successfully!\n");
    }
    else
    {
        printf("Contact deletion cancelled.\n");
    }
}

