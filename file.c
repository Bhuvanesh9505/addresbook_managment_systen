#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fp;

    fp = fopen("contacts.txt", "w");

    if (fp == NULL)
    {
        printf("File could not be opened\n");
        return;
    }

    fprintf(fp, "#%d\n", addressBook->contactcount);

    for (int i = 0; i < addressBook->contactcount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);

    printf("Contacts saved successfully\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *fp;

    fp = fopen("contacts.txt", "r");

    if (fp == NULL)
    {
        printf("File not found\n");
        return;
    }

    fscanf(fp, "#%d\n", &addressBook->contactcount);

    for (int i = 0; i < addressBook->contactcount; i++)
    {
        fscanf(fp, "%[^,],%[^,],%[^\n]\n",
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    fclose(fp);
}