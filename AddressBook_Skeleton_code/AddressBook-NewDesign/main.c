#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    addressBook.contactCount = 0;
    //initialize(&addressBook); // Initialize the address book
    loadContactsFromFile(&addressBook);

    do {
            printf(CYAN"         📒 ADDRESS BOOK MENU          \n"RESET);
            printf(MAGENTA"1. Create contact\n"RESET);
            printf(MAGENTA"2. Search contact\n"RESET);
            printf(MAGENTA"3. Edit contact\n"RESET);
            printf(MAGENTA"4. Delete contact\n"RESET);
            printf(MAGENTA"5. List all contacts\n"RESET);
            printf(MAGENTA"6. Save & Exit\n"RESET);
            printf(CYAN"          Enter your choice: "RESET);
      int res = scanf("%d", &choice);
        if(res != 1)
        {
            printf(RED"INVALID CHOICE...⚠️\n"RESET);
            break;
        }
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                printf(CYAN"Select sort criteria:\n"RESET);
                printf(YELLOW"1. Sort by name\n"RESET);
                printf(YELLOW"2. Sort by phone\n"RESET);
                printf(YELLOW"3. Sort by email\n"RESET);
                printf(CYAN"Enter your choice: "RESET);
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf(GREEN"Saving and Exiting...\n"RESET);
                saveContactsToFile(&addressBook);
                break;
            default:
                printf(RED"Invalid choice. Please try again.\n"RESET);
        }
    } while (choice != 6);
    
       return 0;
}
