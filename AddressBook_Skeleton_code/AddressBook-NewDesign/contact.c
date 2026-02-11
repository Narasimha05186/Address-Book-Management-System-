#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include<ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"


int name_valid(char *name)
{
    int i=0;
    while(name[i] !='\0')
    {
        if(isalpha(name[i]) || name[i]== ' ' || name[i]== '.')
        {
            i++;
        }
        else 
        {
            return 1;
        }    
    }
    return 0;

}
    int mobile_valid(char *phone)
    {
        int i=0;

        if(strlen(phone) !=10)
        {
            return 1;
            
        }
        while(phone[i] !='\0')
        {
            if(!isdigit(phone[i]))
            {
                return 1;
            }
            else
            {
                i++;
            }
        }
        return 0;
    }
    
    int mail_valid(char *mail)
    {
        char *ch = strchr(mail,'@');
        char *sub_string = strstr(mail,".com");
        if(ch && sub_string && ch < sub_string)
        {
            return 0;
        }
        else
        {
            return 1;
        }
    }


    int unique(AddressBook *addressBook,char *phone)
{
    for(int i = 0; i < addressBook->contactCount; i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone) == 0)
        {
            return 0;
        }
    }
    return 1;
}
int unique_mail(AddressBook *addressBook,char *mail)
{
    for(int i = 0; i < addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,mail) == 0)
        {
            return 0;
        }
    }
    return 1;
}


void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    int i, j;

    if(addressBook->contactCount == 0)
    {
        printf(RED"The List of Contacts are Empty...🤷‍♂️🤷‍♂️\n"RESET);
        return;
    }
    switch(sortCriteria)
    {
        case 1:
        for(i = 0; i < addressBook->contactCount - 1; i++)
        {
            for(j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if(strcasecmp(addressBook->contacts[j].name,addressBook->contacts[j+1].name) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        for(i = 0; i < addressBook->contactCount; i++)
        {
            printf("Name     : %-8s, ",addressBook->contacts[i].name);
            printf("Mobile No: %-8s, ",addressBook->contacts[i].phone);
            printf("Email Id : %-8s\n",addressBook->contacts[i].email);
            printf("\n");
        }
        break;

        case 2:
        for(i = 0; i < addressBook->contactCount - 1; i++)
        {
            for(j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if(strcasecmp(addressBook->contacts[j].phone,addressBook->contacts[j+1].phone) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        for(i = 0; i < addressBook->contactCount; i++)
        {
            printf("Name     : %-8s, ",addressBook->contacts[i].name);
            printf("Mobile No: %-8s, ",addressBook->contacts[i].phone);
            printf("Email Id : %-8s\n",addressBook->contacts[i].email);
            printf("\n");
        }
        break;
        case 3:
        for(i = 0; i < addressBook->contactCount - 1; i++)
        {
            for(j = 0; j < addressBook->contactCount - i - 1; j++)
            {
                if(strcasecmp(addressBook->contacts[j].email,addressBook->contacts[j+1].email) > 0)
                {
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j+1];
                    addressBook->contacts[j+1] = temp;
                }
            }
        }
        for(i = 0; i < addressBook->contactCount; i++)
        {
            printf("Name     : %-8s, \n",addressBook->contacts[i].name);
            printf("Mobile No: %-8s, \n",addressBook->contacts[i].phone);
            printf("Email Id : %-8s, \n",addressBook->contacts[i].email);
            printf("\n");
        }
        break;
        default:
        printf(RED"ERROR : INVALID SORT CRITERIA...🤔🤔🤔\n"RESET);
        break;
    }

    
}

















/*void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria

    switch(sortCriteria)
    { 
    case 1:
    //sort by name
    {
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0; j<(addressBook->contactCount)-i-1;j++)
            {
                if(strcasecmp(addressBook -> contacts[j].name,addressBook ->contacts[j+1].name)>0)
                {
                     Contact temp = addressBook ->contacts[j];
                    addressBook -> contacts[j]= addressBook->contacts[j+1];
                    addressBook ->contacts[j+1]= temp;
                }
            }
        }
        //print all the contacts detialsin addressbook, after sorting by name
        for( int i=0;i<addressBook->contactCount; i++)
        {
        printf("Name: %s\n", addressBook->contacts[i].name);    
        printf("Phone no: %s\n", addressBook->contacts[i].phone);
        printf("Email Id: %s\n", addressBook->contacts[i].email);
        printf("\n");
        }
        break;
        
        case 2:
        //sort by phone no
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0; j<(addressBook->contactCount)-i-1;j++)
            {
                if(strcasecmp(addressBook -> contacts[j].name,addressBook ->contacts[j+1].name)>0)
                {
                    Contact temp = addressBook ->contacts[j];
                    addressBook -> contacts[j]= addressBook->contacts[j+1];
                    addressBook ->contacts[j+1]= temp;
                }
            }
        }
        //print all the contacts detialsin addressbook, after sorting by phone no
        for(int i=0;i<addressBook->contactCount; i++)
        {
        printf("Name: %s\n", addressBook->contacts[i].name);    
        printf("Phone no: %s\n", addressBook->contacts[i].phone);
        printf("Email Id: %s\n", addressBook->contacts[i].email);
        printf("\n");
        }
        break;

        case 3:
        //sort by mail id
        for(int i=0;i<addressBook->contactCount-1;i++)
        {
            for(int j=0; j<(addressBook->contactCount)-i-1;j++)
            {
                if(strcasecmp(addressBook -> contacts[j].name,addressBook ->contacts[j+1].name)>0)
                {
                    Contact temp = addressBook ->contacts[j];
                    addressBook -> contacts[j]= addressBook->contacts[j+1];
                    addressBook ->contacts[j+1]= temp;
                }
            }
        }
        //print all the contacts detialsin addressbook, after sorting by Email
        for(int i=0;i<addressBook->contactCount; i++)
        {
        printf("Name: %s\n", addressBook->contacts[i].name);    
        printf("Phone no: %s\n", addressBook->contacts[i].phone);
        printf("Email Id: %s\n", addressBook->contacts[i].email);
        printf("\n");
        }
        break;

        default:
        printf("Invalid Option\n");
    }
}
    
}*/

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */


    /* Define the logic to create a Contacts */ 
    //step:- 1 Read name and validate it
    char name[50],valid;
    do
   {    
        printf("Enter the Name : ");
        getchar();
        scanf("%[^\n]",name);
        valid = name_valid(name);
        if(valid == 1)
        {
            printf("Error...! Entered Name is INVALID...😒\n");
        }
   }while(valid ==1);
    //step:- 2 if valid -> step 3, if not valid -> print error message and go to step 1
    //step:- 3 Read conact and validate it
    char phone[11];
    do
   {    
        printf("Enter the contact Number : ");
        getchar();
        scanf("%[^\n]",phone);
        valid = mobile_valid(phone); 
        if(valid == 1)
        {
            printf("Error...! Entered number is INVALID...😒\n");
        }
   }while(valid==1);

    //step:- 4 if valid -> step 5, if not valid -> print error message and go to step 3
    //step:- 5 Read mail id and validate it
    char email[30];
    do
    {
        printf("Enter the Email Id : ");
        getchar();
        scanf("%[^\n]",email);
        valid = mail_valid(email);
        if(valid==1)
        {
            printf("Error...! Entered email Id is INVALID...😒\n");

        }
    }while(valid==1);  
    
    int index = addressBook->contactCount;
    strcpy(addressBook->contacts[index].name, name);
    strcpy(addressBook->contacts[index].phone, phone);
    strcpy(addressBook->contacts[index].email, email);
    addressBook->contactCount++;      
    printf(GREEN"Contact added successfully! ✅\n"RESET);

    //step:- 6 if valid -> step 7, if not valid -> print error message and go to step 5
    //store the detials in addressbook */
    
}
//..................................Search contact......................................
//Searching by Name

int validate(AddressBook *addressBook,char *choice)
{
    int flag = 0;
    int found = -1;
       for(int i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].name,choice) == 0 ||  strcmp(addressBook->contacts[i].phone, choice) == 0 ||
            strcmp(addressBook->contacts[i].email, choice) == 0)
            {
                printf("Name : %-8s, ",addressBook->contacts[i].name);
                printf("Phone: %-8s, ",addressBook->contacts[i].phone);
                printf("Email: %-8s\n",addressBook->contacts[i].email);
                flag++;
                found = i;
            }
            printf("\n");
        }
        if(flag == 0)
        {
            return -1;
        }
        else
        {
            return found;
        }
}


    int search_by_Name(AddressBook *addressBook, char *name)
    {
        int count = 0;
        int found = -1;
        
        for(int i=0;i< addressBook -> contactCount; i++)
        {
            printf("%s\n", addressBook -> contacts[i].name);
            printf("%s\n", addressBook -> contacts[i].phone);
            printf("%s\n", addressBook -> contacts[i].email);
            count++;
            found =i;
        }
    

    if(count == 0)
    {
        printf("Error...⚠️ Name Not Found\n");
        return -1;
    }
    else if(count >1)
    {
        char phone[11];
        printf("Mltiple Names Found, Select the exart Name\n");
        printf("Enter The Mobile Number: ");
        scanf(" %[^\n]", phone);
         //return search_by_mobile(addressBook,phone);
         int search_by_mobile(AddressBook *addressBook, char *mobile);
    }
    else
    {
        return found;
    }
}

//search by contact number
    int search_by_mobile(AddressBook *addressBook, char *mobile)
    {
        int flag = validate(addressBook,mobile);
        if(flag == -1)
        {
            printf("Error...⚠️ Invalid mobile number\n");
            return -1;
        }
        return flag;
    }

    //search by mail Id

    int search_by_mail(AddressBook *addressbook, char *mail)
    {
        int count = validate(addressbook,mail);
        if(count == -1)
        {
            printf("Error...⚠️ Invalid Email Id\n");
            return -1;
        }
        return count;
    }


void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */

    int choice;
    char name[50];
    char mobile[11];
    char mailid[30];
    printf("1.Name\n2.Phone\n3.Email\n Enter your choice:");
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
        printf("Enter the Name: ");
        scanf(" %[^\n]",name);
        search_by_Name(addressBook,name);
        break;

        case 2:
        printf("Enter the MObile no: ");
        scanf(" %[^\n]",mobile);
        search_by_mobile(addressBook,mobile);
        break;

        case 3:
        printf("Enter the Mail Id: ");
        scanf(" %[^\n]",mailid);
        search_by_mail(addressBook,mailid);
        break;
        
        default:
        printf("Error...⚠️ Invalid\n");
    }
    

}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */

    int choice,ind,edit;
    char new[20],evalid;
    char phone_no[11];
    char mail_id[20];
     printf(MAGENTA"Select Search criteria :\n"RESET);
                printf(MAGENTA"1. Search by name\n"RESET);
                printf(MAGENTA"2. Search by phone\n"RESET);
                printf(MAGENTA"3. Search by email\n"RESET);
                printf(MAGENTA"Enter your choice: "RESET);
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
        printf(GREEN"Search by Name:"RESET);
        scanf(" %[^\n]",new);
        ind = search_by_Name(addressBook,new);
         if (ind == -1)
         { 
            return;
         }
        break;
        case 2:
        printf(GREEN"Search by Phone_No:"RESET);
        scanf(" %[^\n]",phone_no);
        ind = search_by_mobile(addressBook,phone_no);
         if (ind == -1)
         { 
            return;
         }
        break;
        case 3:
        printf(GREEN"Search by Email:"RESET);
        scanf(" %[^\n]",mail_id);
        ind = search_by_mail(addressBook,mail_id);
         if (ind == -1)
        {
         return;
        }
        break;
        default:
        printf(RED"INVALID CRITERIA TO EDIT\n"RESET);
    }
     printf(MAGENTA"Select Edit criteria by:\n"RESET);
                printf(MAGENTA"1. Edit by name\n"RESET);
                printf(MAGENTA"2. Edit by phone\n"RESET);
                printf(MAGENTA"3. Edit by email\n"RESET);
                printf(MAGENTA"Enter your choice: "RESET);
                scanf("%d",&edit);
    switch(edit)
    {
        case 1:
        do
        {
            printf(GREEN"Enter the New_Name:"RESET);
            scanf(" %[^\n]",new);
            evalid = name_valid(new); 
            if(evalid == 1)
            {
                printf(RED"ERROR:Entered name is INVALID...❌❌❌\n"RESET);
            }
        }while (evalid == 1);
        strcpy(addressBook->contacts[ind].name,new);
         printf("Name     : %-8s, ",addressBook->contacts[ind].name);
         printf("Mobile No: %-8s, ",addressBook->contacts[ind].phone);
         printf("Email Id : %-8s\n",addressBook->contacts[ind].email);
        break;
        case 2:
        do
        {
            printf(GREEN"Enter the New_Mobile Number:"RESET);
            scanf(" %[^\n]",phone_no);
            evalid = mobile_valid(phone_no);
            if(evalid == 1)
            {
                printf(RED"ERROR:Entered mobile Number is INVALID...❌❌❌\n"RESET);
            }
        }while(evalid == 1);
        strcpy(addressBook->contacts[ind].phone,phone_no);
         printf("Name     : %-8s, ",addressBook->contacts[ind].name);
         printf("Mobile No: %-8s, ",addressBook->contacts[ind].phone);
         printf("Email Id : %-8s\n",addressBook->contacts[ind].email);
         break;
        case 3:
         do
        {
            printf(GREEN"Enter the New_Email Id:"RESET);
            scanf(" %[^\n]",mail_id);
            evalid = mail_valid(mail_id);
            if(evalid == 1)
            {
                printf(RED"ERROR:Entered Email Id is INVALID...❌❌❌\n"RESET);
            }
        }while(evalid == 1);
        strcpy(addressBook->contacts[ind].email,mail_id);
         printf("Name     : %-8s, ",addressBook->contacts[ind].name);
         printf("Mobile No: %-8s, ",addressBook->contacts[ind].phone);
         printf("Email Id : %-8s\n",addressBook->contacts[ind].email);
         break;
         default:
         printf(RED"ERROR : INVALID TO EDIT\n"RESET);
         return;
    }
    
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */

    int choice,ind;
    char new[20],evalid;
    char phone_no[11];
    char mail_id[20];
     printf(MAGENTA"Select search criteria by:\n"RESET);
                printf(MAGENTA"1. Search by name\n"RESET);
                printf(MAGENTA"2. Search by phone\n"RESET);
                printf(MAGENTA"3. Search by email\n"RESET);
                printf(MAGENTA"Enter your choice: "RESET);
    scanf("%d",&choice);
    switch(choice)
    {
        case 1:
         printf(GREEN"Search by Name:"RESET);
         scanf(" %[^\n]",new);
        ind = search_by_Name(addressBook,new);
        break;
        case 2:
         printf(GREEN"Search by phone_no:"RESET);
         scanf(" %[^\n]",phone_no);
        ind = search_by_mobile(addressBook,phone_no);
        break;
        case 3:
         printf(GREEN"Search by Email:"RESET);
         scanf(" %[^\n]",mail_id);
        ind = search_by_mail(addressBook,mail_id);
        break;
        default:
        printf(RED"INVALID CRITERIA TO DELETE... ⚠️⚠️ \n"RESET);
    }
    int confirm;
    printf(RED"Confirm The Contact To Delete\n1.Yes\n2.No\nEnter the Confirmation:"RESET);
    scanf("%d",&confirm);
    switch(confirm)
    {
        case 1:
            for(int i = ind; i < addressBook->contactCount-1;i++)
            {
                addressBook->contacts[i] = addressBook->contacts[i+1];

            }
             addressBook->contactCount--;
        printf(GREEN"Your Contact is Successfully Deleted\n"RESET);
        break;
        case 2:
        printf(GREEN"Your Contact Is Safe\n"RESET);
        break;
        default:
        printf(RED"PLEASE TRY AGAIN DELETE OR NOT\n"RESET);
        return;
    }
   
   
}
