//DOCUMANTATION:
//NAME                 : SANJAY M
//BATCH_ID             : 26025_045
//PROJECT START DATE   : 07-12-2026
//PROJECT END DATE     : 16-12-2026

//SAMPLE INPUT
//CREATE CONTACT
//Enter name:SANJAY
//Enter phone number:9360377388
//Enter Email ID:sanjaysam@gmail.com

//SAMPLE OUTPUT
// S.NO.  NAME            PHONE           EMAIL                    

//1      SANJAY          9360377388      sanjaysam@gmail.com   




#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("--------------------------------\n");
        printf("ADDRESSBOOK MAIN MENU:\n");
        printf("--------------------------------\n");
        printf("1. CREATE CONTACT\n");
        printf("2. SEARCH CONTACT\n");
        printf("3. EDIT CONTACT\n");
        printf("4. DELETE CONTACT\n");
        printf("5. LIST ALL CONTACTS\n");
        printf("6. EXIT\n");
        printf("---------------------------------\n");
        printf("Enter your choice: ");
       if (scanf("%d", &choice) != 1)
        {
          while (getchar() != '\n');
          continue;
        }

        switch (choice) {
            case 1:
                createContact(&addressBook);// create contact function
                break;
            case 2:
                searchContact(&addressBook); //search contact function
                break;
            case 3:
                editContact(&addressBook);  //edit contact function
                break;
            case 4:
                deleteContact(&addressBook);  //delete contact function
                break;
            case 5:
                printf("Select sort criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone\n");
                printf("3. Sort by email\n");
                printf("Enter your choice: ");
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);// list contact function
                break;
            case 6:
                printf("SAVING AND EXITING...\n");
                saveContactsToFile(&addressBook);  //save and exit function
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
       return 0;
}
