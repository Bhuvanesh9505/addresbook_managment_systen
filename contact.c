#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"


int validate_name(char *str);
int validate_phone(char *str);
int valid_email(char *str);
//int searchcontact(AddressBook *addressBook);
int search_by_name(AddressBook *addressBook);
int search_by_phone(AddressBook * addressBook);
int search_by_email(AddressBook * addressBook);
//void listallContacts(AddressBook *addressBook);
void relistContacts(AddressBook *addressBook,int index);

void relistContacts(AddressBook *addressBook,int index)
{
    printf("\n----- Contact List -----\n");

   // for(int i = 0; i < addressBook->contactcount; i++)
   // {
       // printf("Contact %d\n", i + 1);
        printf("Name  : %s\n", addressBook->contacts[index].name);
        printf("Phone : %s\n", addressBook->contacts[index].phone);
        printf("Email : %s\n", addressBook->contacts[index].email);
        printf("------------------------\n");
   // }
}
void listallContacts(AddressBook *addressBook)
{
        AddressBook *ad = addressBook;
        //buble sort
    for(short i = 0; i < ad->contactcount-1; i++){
        for(short j = 0; j < ad->contactcount-i-1; j++){
            if(strcmp(ad->contacts[j].name, ad->contacts[j+1].name) > 0){
                //swap contacts
                Contact temp = ad->contacts[j];
                ad->contacts[j] = ad->contacts[j+1];
                ad->contacts[j+1] = temp;
            }
        }
    }
    printf("-----------------------------------------------------------------------------\n");
    printf("|                               ADDRESS BOOK                                |\n");
    printf("*****************************************************************************\n");
    printf("| %-3s | %-25s | %-10s | %-25s |\n","S.No", "Name", "Phone", "Email");
    printf("-----------------------------------------------------------------------------\n");

    for(short i = 0; i < ad->contactcount; i++)
    {
        printf("|  %-3d | %-25s | %-10s | %-25s |\n", 
            i+1, 
            ad->contacts[i].name, 
            ad->contacts[i].phone, 
            ad->contacts[i].email);
    }
    printf("-----------------------------------------------------------------------------\n");
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactcount = 0;

    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook){
    saveContactsToFile(addressBook); // Save contacts to file
    exit(0);
}


void createcontact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */

    char str[30], str1[30], str2[30];


    int res;

    do{
        printf("Enter the name : ");
        scanf(" %29[^\n]", str);

         res = validate_name(str);

    } while(res == 0);
   
   // printf("Enter the name : ");
     //   scanf("%s", str);
     int re,flag;
    do{
        do{
    printf("Enter the phone : ");
    scanf(" %10s", str1);
       flag=0;
      for (int i = 0; i < addressBook->contactcount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, str1) == 0)
        {
            flag = 1;
            break;
        }
    }

    if (flag == 1)
    {
        printf("Phone number already exists. Re-enter the number.\n");
        continue;
    }
      }while(flag==1);
     re = validate_phone(str1);

    }while(re == 0);

    int reu;
    do{
        do{
    printf("Enter the email : ");
    scanf("%s", str2);
    

    int flag=0;

    for(int i=0;i< addressBook->contactcount;i++)
    {
        if(strcmp(addressBook->contacts[i].email, str2)==0)
        {
            flag=1;
            break;
        }

    }
    if (flag == 1)
    {
        printf("email number already exists. Re-enter the email.\n");
        continue;
    }
     }while(flag==1);
     reu=valid_email(str2);
    }while(reu==0);


    strcpy(addressBook->contacts[addressBook->contactcount].name,str);
    strcpy(addressBook->contacts[addressBook->contactcount].phone,str1);
    strcpy(addressBook->contacts[addressBook->contactcount].email,str2);


    addressBook->contactcount++;
   
}

int searchcontact(AddressBook *addressBook) 
{
    // Define the logic for search 
    while(1)
    {
    int choise;

     printf("enter the option 1. search by name 2.search by number  3.search by email\n");
    printf("enter the option:");
    scanf("%d", &choise);

   // if(choise>=1 && choise<=3)

    switch(choise)
    {
        case 1:
            return search_by_name(addressBook);        //it will return index value
            break;
        case 2:
            return search_by_phone(addressBook);
            break;
        case 3:
              return search_by_email(addressBook);
              break;
        default:
             printf("Invalid choice. Enter 1 to 4.\n");

    }
}

}

void editContact(AddressBook *addressBook)
{
	int index;

    index=searchcontact(addressBook);

    if(index == -1)
    {
        return;
    }

    int option;
    printf("enter which one you want to change 1.name 2.phone number 3.email\n");
    printf("enter what you want:");
    scanf("%d",&option);
    switch(option)
    {
        case 1:
         printf("Enter new name: ");
        scanf(" %29[^\n]", addressBook->contacts[index].name);
        printf("Name updated successfully\n");
        break;
        case 2:
         printf("Enter new number: ");
         scanf(" %29[^\n]", addressBook->contacts[index].phone);
         printf("phone number updated successfully\n");
         break;
         case 3:
          printf("Enter new email: ");
          scanf(" %29[^\n]", addressBook->contacts[index].email);
          printf("email updated successfully\n");
          break;
          default:
          printf("enter valid number between 1 to 3\n");


    }

   
    
    
    
    


    
    
}
void deleteContact(AddressBook *addressBook)
{
    int index = searchcontact(addressBook);

    if(index == -1)
    {
        return;
    }

    for(int i = index; i < addressBook->contactcount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactcount--;

    printf("Contact deleted successfully!\n");
}


int validate_name(char *str)
{
   
    for(int i = 0; str[i]; i++)
    {
        if(!((str[i] >= 'A' && str[i] <= 'Z') || (str[i] == ' ')||(str[i] >= 'a' && str[i] <= 'z')))
        {
            printf("Invalid name\n");
            return 0; // invalid
        }
    }

    return 1; // valid
}



int validate_phone(char *str)
{
    if(!(strlen(str)==10))
    {
        printf("-----------------------\n");
        printf("invalid phone number\n");
        printf("-----------------------\n");
        
        return 0;
    }
    for(int i = 0; str[i]; i++)
    {
        if(!((str[i] >= '0' && str[i] <= '9')))
        {
            printf("Invalid phone\n");
            return 0; // invalid
        }
    }

    return 1; // valid


}
int valid_email(char *email)
{
    int i=0;
    //letter starting
    if(!(email[i]>='a' && email[i] <='z'))
    {
        return 0;
    }
    while(email[i]>='a' && email[i] <='z')
        i++;
    

    //number
    while(email[i]>='0'&&email[i]<='9')
     i++;
    
     // posibality after number chance to be a eg:adsfdsf
    while(email[i]>='a' && email[i] <='z')
    i++;
    
     //@
    if(email[i]!='@')
    {
        return 0;
        
    }
    i++;
    //like:gmail
     if(!(email[i]>='a' && email[i] <='z'))
    {
        return 0;
    }
    while(email[i]>='a' && email[i] <='z')
    i++;
        //  like :   .
    if(email[i]!='.')
    {
        return 0;
        
    }
    i++;
 // com
     if(!(email[i]>='a' && email[i] <='z'))
    {
        return 0;
    }
    while(email[i]>='a' && email[i] <='z')
    i++;
    

    if(email[i] == '\0')
    return 1;

return 0;
}
//search_by_name(addressBook);

int search_by_name(AddressBook *addressBook)
{
    char str[30];

    printf("Enter a name: ");
    scanf(" %29[^\n]", str);

    for(int i = 0; i < addressBook->contactcount; i++)
    {
        if(strstr(addressBook->contacts[i].name, str) != NULL)
        {
            printf("Name found at index %d\n", i);
            relistContacts(addressBook, i);
            return i;
        }
    }

    printf("Contact not found\n");
    return -1;
}


    //count ==> 0 ==> return -1;
    //count ==> more then 1 ==> return search_by_phone(addressBook);
   // count ==> 1 ==> return matching index



int search_by_phone(AddressBook * addressBook)
{
    char str[11];

    printf("enter the number:");
    scanf("%10s",str);

    for(int i=0;i<addressBook->contactcount;i++)
    {
        if (strcmp(str,addressBook->contacts[i].phone)==0)
        {
            printf("search phonenumber is found at index :%d",i);
             relistContacts(addressBook,i);
            return i;
            
        }

    
    }
    printf("contact not found\n ");
    return -1;
}
int search_by_email(AddressBook *addressBook)
{
    {
    char str[40];

    printf("enter the email:");
    scanf("%39s",str);

    for(int i=0;i<addressBook->contactcount;i++)
    {
        if (strcmp(str,addressBook->contacts[i].email)==0)
        {
            printf("search email is found at index :%d",i);
             relistContacts(addressBook,i);
            return i;
            
        }

    
    }
    printf("email not found\n ");
    return -1;
}

}

