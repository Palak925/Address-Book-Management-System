#include <stdio.h>
#include "file.h"


void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;

    // Open file in write mode
    fp = fopen("contacts.csv", "w");

    if(fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }
    
    fprintf(fp, "%d\n", addressBook->contactCount);
    // Write all contacts into the file
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully!\n");
}



void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;

    fp = fopen("contacts.csv", "r");

    if(fp == NULL)
    {
        printf("No saved contacts found!\n");
        return;
    }

    fscanf(fp, "%d\n", &addressBook->contactCount);

for(int i = 0; i < addressBook->contactCount; i++)
{
    fscanf(fp, "%49[^,],%19[^,],%49[^\n]",
           addressBook->contacts[i].name,
           addressBook->contacts[i].phone,
           addressBook->contacts[i].email);
}
    fclose(fp);

    printf("Contacts loaded successfully!\n");
}

