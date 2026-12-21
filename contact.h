#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook, int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
int name_val(char name[]);
int ph_num_val(char ph[]);
int mail_formate_val(char email[]);
int by_name(AddressBook *addressBook);
int by_phone(AddressBook *addressBook);
int by_mail(AddressBook *addressBook);
int mail_u_val(char mail[],AddressBook *adressbBook);
int ph_u_val(char ph[],AddressBook *addressBook);
void ed_name(AddressBook *addressBook);
void ed_phone(AddressBook *addressBook);
void ed_email(AddressBook *addressBook);
void ed_alldet(AddressBook *addressBook);

#endif
