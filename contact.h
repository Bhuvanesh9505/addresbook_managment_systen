#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactcount; 
} AddressBook;

void createcontact(AddressBook *addressBook);
int searchcontact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
//void listallContacts(AddressBook *addressBook,int index);
void initialize(AddressBook *addressBook);
void listallContacts(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
//void validate_name(str);

int validate_name(char *str);

#endif
