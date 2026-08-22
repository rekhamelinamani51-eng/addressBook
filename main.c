/*Name: Rekha Ninganagouda Melinamani
Date:30/07/2026 
title of the project:Address Book
Description: made this address book project in C . 
it will handles the usual stuff adding, editing,deleting, searching
and listing contacts and stores everything in a CVS file so the 
data styes saved even after the programm closed or reopen.
used structure to organize contact inf, arrays to hold multiple entries,
functions to keep the code clean and pointers to pass data around efficiently.*/


#include <stdio.h>
#include "contact.h"
#include<unistd.h>


int main() 
{
    int choice;
    AddressBook addressBook;
    initialize(&addressBook);
    int i;
    for(i=0; i<=100; i++)
    {
        printf("Loading...............%d%%\r",i);
        usleep(10000);
        fflush(stdout);
    }
   
    // initialize(&addressBook); // Initialize the address book

    do // main menu
    {
        printf("\n+------------------------+\n");
        printf("|    ADDRESS BOOK MENU   |\n");
        printf("+------------------------+\n");
        printf("|1. |  Create contact    |\n");
        printf("|2. |  Search contact    |\n");
        printf("|3. |  Edit contact      |\n");
        printf("|4. |  Delete contact    |\n");
        printf("|5. |  List all contacts |\n");
    	printf("|6. |  Save and Exit     |\n");
        printf("|7. |  Exit              |\n");
        printf("+------------------------+\n");		
        
        printf("Enter your choice: ");
        if(scanf("%d", &choice)!=1)
        {
            printf("Invalid Input! please enter a number.\n");
            while(getchar()!=1);
            continue;
        }
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook); // createcontact function
                break;
            case 2:
                searchContact(&addressBook);//search contct function
                break;
            case 3:
                editContact(&addressBook);//edit contact fuction
                break;
            case 4:
                deleteContact(&addressBook);//delet contact function
                break;
            case 5:          
                listContacts(&addressBook);//list the all contscts
                break;
            case 6:
                for(int i=0;i<=100;i++)
                {
                    printf("saving......%d%%\r",i);
                    usleep(10000);
                    fflush(stdout);
                }
                
                saveContactsToFile(&addressBook);// save tha contact function
                printf("\nSaving and Exiting...\n");
                return 0;
            case 7:
                printf("EXIT.\n");//Exit without save contacts
                break;
        
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
    return 0;
}
