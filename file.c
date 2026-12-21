#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) //save contacts
{
    FILE *fp=fopen("contacts.txt","w");
    if(fp==NULL)
    {
        printf("File not found.\n");
        return ;
    }
    int i;
    for(i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s|%s|%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
  
}



void loadContactsFromFile(AddressBook *addressBook)//load contacts
{
    FILE *fp=fopen("contacts.txt", "r");

    if(fp==NULL)
    {
        return;
    }

    addressBook->contactCount = 0;

    for(int i=0; i< MAX_CONTACTS;i++)
    {
        if(fscanf(fp," %49[^|]|%19[^|]|%49[^\n]",
                  addressBook->contacts[i].name,
                  addressBook->contacts[i].phone,
                  addressBook->contacts[i].email) != 3)
        {
            break;
        }

        addressBook->contactCount++;
    }

    fclose(fp);
}

    

