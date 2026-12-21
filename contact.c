#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"


void listContacts(AddressBook *addressBook, int sortCriteria) 
{ 
    // Sort contacts based on the chosen criteria
   int j,i,res;
   Contact temp; 
   if(addressBook->contactCount==0)
   {
    printf("No contacts found.\n");
    return;
   }
   

   //bubble sorting
   for(i=0;i<addressBook->contactCount-1;i++)
   {
     for(j=0;j<addressBook->contactCount-1-i;j++)
       {
         switch(sortCriteria)
         {
            case 1:
            res=strcmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name); //name comparision
            break;

            case 2:
            res=strcmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone);  //phone number comparision
            break;

            case 3:
            res=strcmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email);  //mail comparision
            break;

            default:
            printf("Invalid choice.\n");
            break;
         }
         //swaping
         if(res>0)
         {
            temp=addressBook->contacts[j];
            addressBook->contacts[j]=addressBook->contacts[j+1];
            addressBook->contacts[j+1]=temp;
         }
        }
   }
   //listing the contact
   printf("-------------------CONTACT DETAILS-------------------\n");
   printf("%-6s %-15s %-15s %-25s\n\n", "S.NO.", "NAME", "PHONE", "EMAIL");
      
   for(i=0;i<addressBook->contactCount;i++)
   { 
     printf("%-6d %-15s %-15s %-25s\n\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
   }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
    //temprory storage
    char name[50];
    char phone[20];
    char email[50];
    

     if(addressBook->contactCount>=MAX_CONTACTS)   // Check whether maximum contact limit is reached or not.
     {
        printf("Addressbook is full.\n");
        return;
     } 
     int option;
     do
     {
        //get valid name
        lable1:
        printf("Enter name:");
        scanf(" %49[^\n]",name);
       int ret= name_val(name);    //validation part
       if(ret==0)
       {
          printf("Invalid name.");
          goto lable1;
       }


        //get valid phone number number
        lable2:
        printf("Enter phone number:");
        scanf("%19s",phone);
        int res=ph_num_val(phone);
        if(res==0)
        {
            printf("Invalid phone number.\n");
            goto lable2;
        }
        res=ph_u_val(phone,addressBook);
        if(res==0)
        {
            goto lable2;
        }
       

        //get valid email
        lable3:
        printf("Enter Email ID:");
        scanf("%49s",email);
        int res1=mail_formate_val(email);
        if(res1==0)
        {
            printf("Invalid email.\n");
            goto lable3;
        }
        int unique=mail_u_val(email,addressBook);
        if(unique==0)
        {
            goto lable3;
        }
        //adding the validated name,phone number,email to the addressbook using strcpy
        strcpy(addressBook->contacts[addressBook->contactCount].name,name);
        strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
        strcpy(addressBook->contacts[addressBook->contactCount].email,email);

         printf("Contact created successfully...\n");
        //incrementing the contactcount
        addressBook->contactCount++;

        printf("Do you want to continue...Yes->1/No->0\n");
        scanf("%d",&option);
        getchar();



     }while(option);
    
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    int option;
     printf("Search Options\n");
       printf("Search by:");
       printf("\n1.name\n2.phone\n3.email\n4.exit\n\n");
     
    do
    {
          printf("Enter Your Option:");
          scanf("%d",&option);
          printf("\n");
       switch(option)
      {
         case 1:
         by_name(addressBook);  //search by name
         break;

         case 2:
         by_phone(addressBook);  //search by phone number
         break;

         case 3:
         by_mail(addressBook);  //search by email
         break;
        
         case 4:
         printf("Exiting...\n");
         break;

         default:
         printf("Invalid option.\n");
         break;
        }
    }while(option!=4);
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */
    int choice;
    printf("Edit options:\n");
    printf("1.Name\n2.Phone\n3.Email\n4.All Details\n5.Exit\n");


    do
    {
        printf("Enter your choice:");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
            ed_name(addressBook);  //edit name
            break;

            case 2:
            ed_phone(addressBook);  //edit phone number
            break;

            case 3:
            ed_email(addressBook);  //edit email
            break;

            case 4:
            ed_alldet(addressBook);  //edit all details
            break;

            case 5:
            printf("Exiting edit menu...\n");
            break;

            default:
            printf("Invalid Choice...\n");
            break;
        }
    }while(choice!=5);
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int i,res,choice;
    char confirm;
    printf("\nDELETE OPTION\n");
    printf("1.Name\n2.Phone\n3.Email\n4.Exit\n");
    printf("Enter Your Option: ");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
         res=by_name(addressBook);  //delete using name.
        break;

        case 2:
        res=by_phone(addressBook);  //delete using phone number     
        break;   

        case 3:
        res=by_mail(addressBook);   //delete using email
        break;

        case 4:
        printf("Exited...\n");
        return;
        break;

        default:
        printf("Invalid Option.\n");
        return;
        break;
    }
    if(res==-1)
    {
        return;
    }
    printf("Please Confirm Delete: (Y/N)\n");   //getting conformationform the user to delete.
    char opt;
    scanf(" %c",&opt);
    if(opt=='y'||opt=='Y')
    {
      for(i=res;i<addressBook->contactCount-1;i++)          
      {
        addressBook->contacts[i]=addressBook->contacts[i+1];
      }
      addressBook->contactCount--;
     printf("Contact Deleted Successfully.\n");
    }
    else
    {
        printf("Deletion Cancelled.\n");
    }
   
}


//name validation
int name_val(char name[])
{
    int i,count=0;
    if(name[0]=='\0')
    {
        return 0;
    }
    for(i=0;name[i]!='\0';i++)
    {
        if((name[i]>='A'&&name[i]<='Z')||     //checking condition
        (name[i]>='a'&&name[i]<='z'))
        {
            count++;
        }
        else if(name[i]==' ')
        {
            continue;
        }
        else
        {
            printf("Name should only contain alphabets.\n");
            return 0;
        }
    }
    if(count>=3)
    {
        return 1;
    }
        printf("Name must contain atleast 3 characters.\n");
        return 0;
}

//phone number validation
int ph_num_val(char ph[])
{
    int i=0;
    while(ph[i])
    {
        if(ph[i]<'0'||ph[i]>'9')
        {
            printf("Only numbers are allowed.\n");
            return 0;
        }
       
        i++;
    }
     if(ph[0]<'6'||ph[0]>'9')
        {
            printf("First number must be between 6 and 9.\n");
            return 0;
        }
    int len=i;
    if(len!=10)
    {
        printf("Phone number must contain 10 digits.\n");
        return 0;
    }
    return 1;
   
}


//email verification
int mail_formate_val(char email[])
{
    int i,at_count=0,d_count=0;
    int at_pos=-1,d_pos=-1;

    if(email[0]=='\0')
    {
        return 0;
    }
   

    for(i=0;email[i]!='\0';i++)
    {
       if(email[i]==' ')
       {
        printf("No space allowed.\n");
        return 0;
       }
       if((email[i]<'a'||email[i]>'z')&&email[i]!='@'&&email[i]!='.'&&(email[i]<'0'||email[i]>'9'))
       {
        
           return 0;
       }
       if(email[i]=='@')
       {
         at_pos=i;
         at_count++;
       }
       if(email[i]=='.')
       {
         d_pos=i;
         d_count++;
       }
      
    }
    if(at_count>1)
    {
        printf("Multiple '@' symbols are not allowed.\n");
        return 0;
    }
    if(at_count==0)
    {
        printf("Missing '@' symbol.\n");
        return 0;
    }
    if(d_count>1)
    {
        printf("Multiple '.' symbols are not allowed.\n");
        return 0;
    }
    else if(d_count==0)
    {
        printf("Missing '.' symbol.\n");
        return 0;
    }
    if(d_pos<=at_pos+1)
    {
        return 0;
    }
    i=0;
    while(email[i])
    {
        i++;
    }
    int len=i;
    if(len<5)
    {
        return 0;
    }
    if(email[len-1]=='m'&&email[len-2]=='o'&&email[len-3]=='c'&&email[len-4]=='.')
    {
        return 1;
    }
    return 0;
   
}
//phone number uniqueness checking
int ph_u_val(char ph[],AddressBook *addressBook)
{
     int i;
     for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,ph)==0)
        {
            printf("phone already exists,please re-enter.\n");
            return 0;
        }
    }
    return 1;
}

//mail uniqueness checking
int mail_u_val(char mail[],AddressBook *addressBook)
{
    int i;
     for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,mail)==0)
        {
            printf("Email already exists,please re-enter.\n");
            return 0;
        }
    }
    return 1;
}

//search by name function
int by_name(AddressBook *addressBook)
{
    int i,found=0;
    char name[50];
    lable11:
    printf("Enter name to search:");        //gitiing input from the user
    scanf(" %49[^\n]",name);

    for(i=0;i<addressBook->contactCount;i++)
    {
       if(strstr(addressBook->contacts[i].name,name)!=NULL)          //checking the input
        {
            printf("\nNAME: %s\nPHONE NO: %s\nEMAIL: %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            found=1;
            
        }
    }
    if(found==0)
    {
        printf("No Contact found.\n");
        return -1;
        
    }
    return i;

}

//search by phone number
int by_phone(AddressBook *addressBook)
{
    int i,found=0;
    char phone[20];
    lable12:
    printf("Enter the Phone No to search:");   //getting input from the user
    scanf("%19s",phone);
    int res=ph_num_val(phone);                //phone validation
    if(res==0)
    {
        printf("Phone number is invalid,please Re-enter the number.\n");
        goto lable12;
    }
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0)      //checking the whether  the number is present
        {
             printf("\nNAME: %s\nPHONE NO: %s\nEMAIL: %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            found=1;
            return i;
        }
    }
    if(found==0)
    {
        printf("No Contacts found.\n");
        return -1;
    }
    return i;
}

//search by email

int by_mail(AddressBook *addressBook)
{
    int i,found=0;
    char mail[50];
    lable13:
    printf("Enter the email to search:");   //getting input from the user
    scanf("%49s",mail);
    int res=mail_formate_val(mail);                 //email validation
    if(res==0)
    {
        printf("Email is invalid,please Re-enter the email.\n");
        goto lable13;
    }
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,mail)==0)          //checking the input
        {
             printf("\nNAME: %s\nPHONE NO: %s\nEMAIL: %s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            found=1;
            return i;
        }
    }
    if(found==0)
    {
        printf("No Contacts found.\n");
        return -1;
    }
    return i;

}

// edit name
void ed_name(AddressBook *addressBook)
{
    int i,found=0,pos=0;
    char edit[30];
    lable21:
    printf("Enter name:");  //getting name from the user
    scanf("%29s",edit);
    int ret=name_val(edit);  //validating the name
    if(ret==0)
    {
        printf("Invalid Name.\n");
        goto lable21;
    }
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].name,edit)==0)  //comparing the name to check whether it is there or not
        {
            found=1;
            pos=i;
            break;

        }
    }
    if(found==0)
    {
        printf("No Contact found, Please Re-enter.\n");
        goto lable21;
    }
    char n_name[30];
    lable22:
    printf("Enter new name: ");  //asking for new name from the user
    scanf("%29s",n_name);
    int res=name_val(n_name);   //validating new name
    if(res==0)
    {
        printf("Invalid Name.\n");
        goto lable22;
    }
    strcpy(addressBook->contacts[pos].name,n_name);  // editing or storing the old name using new name
    printf("\nName Updated successfully.\n");
}



//edit phone number
void ed_phone(AddressBook *addressBook)
{
    int i,found=0,p_pos=0;
    char phno[20];
    lable31:
    printf("Enter phone number: ");  //getting phone number tfrom the user
    scanf("%19s",phno);
    int ret=ph_num_val(phno);        //validating the phone number
    if(ret==0)
    {
        printf("Invalid Number.\n");
        goto lable31;
    }
    
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phno)==0)   //checking whether the number is the or not
        {
            
            found=1;
            p_pos=i;
            break;
        }
    }
    if(found==0)
    {
        printf("\nNo Contact found,please Re-enter. \n");
        goto lable31;
    }
    char n_phno[20];
    lable32:
    printf("Enter new number: ");    //getting new number
    scanf("%19s",n_phno);
    int res=ph_num_val(n_phno);     //validating new number
    if(res==0)
    {
        printf("Invalid Number.\n");
        goto lable32;
    }
  //uniqueness checking
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(i!=p_pos && strcmp(addressBook->contacts[i].phone,n_phno)==0) //checking the new number is unique or not
        {
            printf("\nNumber Already Exists.\n");
            printf("Please Re-enter\n");
             goto lable32;    
        }
    }
      
    strcpy(addressBook->contacts[p_pos].phone,n_phno);  //stroring the new number
    printf("\nPhone number updated successfuly.\n");
}

//edit email

void ed_email(AddressBook *addressBook)
{
     int i,found=0,e_pos=0;
     char mail[50];
     lable41:
     printf("Enter mail: ");  //getting input from user
     scanf("%49s",mail);
     int ret=mail_formate_val(mail);  //validating user input
     if(ret==0)
     {
        printf("Invalid email.\n");
        goto lable41;
     }
     for(i=0;i<addressBook->contactCount;i++)
     {
        if(strcmp(addressBook->contacts[i].email,mail)==0)  //checking if it is present or not
        {
            found=1;
            e_pos=i;
            break;
        }
     }
     if(found==0)
     {
        printf("No Contact found,Re-enter.\n");
        goto lable41;
     }

     char n_mail[50];
     lable42:
     printf("Enter new mail: ");    //getting new mail from the user
     scanf("%49s",n_mail);
     int res=mail_formate_val(n_mail);     //validating new mail
     if(res==0)
     {
        printf("Invalid Email.\n");
        goto lable42;
     }
     for(i=0;i<addressBook->contactCount;i++)
     {
        if(i!=e_pos && strcmp(addressBook->contacts[i].email,n_mail)==0)  //validating it is unique or not
        {
            printf("Email already exists.\n");
            printf("Please Re-enter the email.\n");
            goto lable42;
        }
     }
     strcpy(addressBook->contacts[e_pos].email,n_mail);   //storing the new mail
     printf("Email updated succssesfully\n");
}

//edit all details
void ed_alldet(AddressBook *addressBook)
{
    int i, found = 0, pos = -1;

    char e_ph[20];
    char e_name[50];
    char e_mail[50];

    // Find existing contact using phone number
    printf("Enter phone number: ");
    scanf("%19s", e_ph);

    if(ph_num_val(e_ph) == 0)
    {
        printf("Invalid phone number.\n");
        return;
    }

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone, e_ph) == 0)
        {
            found = 1;
            pos = i;
            break;
        }
    }

    if(found == 0)
    {
        printf("No contact found.\n");
        return;
    }

    // Get new name
    printf("Enter new name: ");
    scanf(" %49[^\n]", e_name);

    if(name_val(e_name) == 0)
    {
        printf("Invalid name.\n");
        return;
    }

    // Get new phone
    printf("Enter new phone: ");
    scanf("%19s", e_ph);

    if(ph_num_val(e_ph) == 0)
    {
        printf("Invalid phone number.\n");
        return;
    }

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(i != pos &&
           strcmp(addressBook->contacts[i].phone, e_ph) == 0)
        {
            printf("Phone number already exists.\n");
            return;
        }
    }

    // Get new email
    printf("Enter new email: ");
    scanf("%49s", e_mail);

    if(mail_formate_val(e_mail) == 0)
    {
        printf("Invalid email.\n");
        return;
    }

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if(i != pos &&
           strcmp(addressBook->contacts[i].email, e_mail) == 0)
        {
            printf("Email already exists.\n");
            return;
        }
    }

    // Update all details
    strcpy(addressBook->contacts[pos].name, e_name);
    strcpy(addressBook->contacts[pos].phone, e_ph);
    strcpy(addressBook->contacts[pos].email, e_mail);

    printf("All details updated successfully.\n");
}

