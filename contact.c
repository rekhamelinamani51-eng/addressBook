#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) // list of all contacts
{
    Contact temp;
    if (addressBook->contactCount == 0)
    {
        printf("no contact found\n");
        return;
    }

    // Sort contacts alphabetically by name
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if (strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
            {
                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    // Print header once outside the loop
    printf("-----------------------------------------------------------------------------\n");
    printf("|                               ADDRESS BOOK                                |\n");
    printf("*****************************************************************************\n");
    printf("| %-3s | %-25s | %-10s  | %-25s  |\n", "S.No", "NAME", "PHONE", "EMAIL");
    printf("-----------------------------------------------------------------------------\n");

    // Print one row per contact, S.No starting at 1
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-3d  | %-25s  | %-10s  | %-25s  |\n",
               i + 1,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }

    printf("-----------------------------------------------------------------------------\n");
}
int isEmailTaken(AddressBook *addressBook, char *email)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, email) == 0)
        {
            return 1;
        }
    }
    return 0;
}
//Returns 1 if the phone number already exists in the address book 0 otherwise 
int isPhoneTaken(AddressBook *addressBook, char *phone)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].phone, phone) == 0)
        {
            return 1;
        }
    }
    return 0;
}


void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);
    

    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
  
}
void createContact(AddressBook *addressBook)// to creat new contact
{
    int res;
    char str[30], str1[30], str2[30];

    if (addressBook->contactCount >= MAX_CONTACTS)
    {
        printf("Address book is full. Cannot add more contacts.\n");
        return;
    }

    do
    {
        printf("Enter the name : ");
        scanf(" %29[^\n]", str);
        res = validate_name(str);
    } while (res == 0);

    do
    {
        printf("Enter the phone : ");
        scanf("%29s", str1);
        res = validate_phone(str1);
        if (res == 1 && isPhoneTaken(addressBook, str1))
        {
            printf("phone number already exists\n");
            res = 0;
        }
    } while (res == 0);

    do
    {
        printf("Enter the email : ");
        scanf("%29s", str2);
        res = validate_email(str2);
        if (res == 1 && isEmailTaken(addressBook, str2))
        {
            printf("email already exists\n");
            res = 0;
        }
    } while (res == 0);

    strcpy(addressBook->contacts[addressBook->contactCount].name, str);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, str1);
    strcpy(addressBook->contacts[addressBook->contactCount].email, str2);

    addressBook->contactCount++;
    printf("contact created successfully\n");
}
   

void searchContact(AddressBook *addressBook)// search in contact list 
{
    int choice;
    int index = -1;
    printf("***************************************\n");    
        printf("|             SEARCH MODE             |\n");
        printf("---------------------------------------\n");
        printf("|   1   |   %-25s |\n","SEARCH BY NAME ");
        printf("|   2   |   %-25s |\n","SEARCH BY PHONE");
        printf("|   3   |   %-25s |\n","SEARCH BY EMAIL");
        printf("---------------------------------------\n"); 
        printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1)
    {
        clear_input_buffer();
        printf("invalid choice\n");
        return;
    }
    switch (choice)// we need to mention search by name or phone or email
    {
    case 1:
        index = search_by_name(addressBook);
        break;
    case 2:
        index = search_by_phone(addressBook);
        break;
    case 3:
        index = search_by_email(addressBook);
        break;
    default:
        printf("invalid choice\n");
        return;
    }

    if (index != -1)
    {
        printf("\nContact found:\n");
        printf("Name  : %s\n", addressBook->contacts[index].name);
        printf("Phone : %s\n", addressBook->contacts[index].phone);
        printf("Email : %s\n", addressBook->contacts[index].email);
    }
    else
    {
        printf("contact not found\n");
    }
}

void editContact(AddressBook *addressBook)// we need to mention which contact need to edit
{
    int choice;

    printf("***************************************\n");    
        printf("|              EDIT MODE              |\n");
        printf("---------------------------------------\n");
        printf("|   1   |   %-25s |\n","EDIT NAME ");
        printf("|   2   |   %-25s |\n","EDIT PHONE");
        printf("|   3   |   %-25s |\n","EDIT EMAIL");
        printf("---------------------------------------\n"); 
        printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
            editContactByName(addressBook);
            break;
        case 2:
            editContactByPhone(addressBook);
            break;
        case 3:
            editContactByEmail(addressBook);
            break;
        default:
            printf("Invalid choice\n");
            break;
    }
}

void editContactByName(AddressBook *addressBook)// edit contact by name
{
    char name[30];
    char str[30];
    int index = -1;
    int res;

    printf("enter name of contact to edit:");
    scanf(" %29[^\n]", name);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(name, addressBook->contacts[i].name) == 0)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("contact not found\n");
        return;
    }

    do
    {
        printf("enter new name:");
        scanf(" %29[^\n]", str);
        res = validate_name(str);
    } while (res == 0);

    strcpy(addressBook->contacts[index].name, str);
    printf("Contact updated successfully\n");
}
void editContactByPhone(AddressBook *addressBook)//edit contact bt phone number
{
    char phone[20];
    char str[30], str1[11], str2[30];
    int index = -1;
    int res;

    printf("enter phone number of contact to edit:");
    scanf("%19s", phone);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(phone, addressBook->contacts[i].phone) == 0)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("contact not found\n");
        return;
    }

    
    do
    {
        printf("enter new phone:");
        scanf("%10s", str1);
        res = validate_phone(str1);
    } while (res == 0);

    

    
    strcpy(addressBook->contacts[index].phone, str1);
    
    printf("Contact updated successfully\n");
}

void editContactByEmail(AddressBook *addressBook)//edit contact by email
{
    char email[30];
    char str2[30];
    int index = -1;
    int res;

    printf("enter email of contact to edit:");
    scanf("%29s", email);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(email, addressBook->contacts[i].email) == 0)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("contact not found\n");
        return;
    }

    do
    {
        printf("enter new email:");
        scanf("%29s", str2);
        res = validate_email(str2);
        if (res == 1 && isEmailTaken(addressBook, str2))
        {
            printf("email already exists\n");
            res = 0;
        }
    } while (res == 0);

    strcpy(addressBook->contacts[index].email, str2);
    printf("Contact updated successfully\n");
}
void deleteContact(AddressBook *addressBook)// delet the contact from list
{
    char name[30];
    int index = -1;

    printf("enter name of contact to delete:");
    scanf(" %29[^\n]", name);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(name, addressBook->contacts[i].name) == 0)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("Contact not found\n");
        return;
    }

    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    printf("contact deleted successfully\n");
}
int validate_name(char *str)// validate by name means it will check name will start with only letters
{
    if (str[0] == '\0')
    {
        printf("Invalid name\n");
        return 0;
    }
    for (int i = 0; str[i]; i++)
    {
        if (!((str[i] >= 'A' && str[i] <= 'Z') || str[i] == ' ' || (str[i] >= 'a' && str[i] <= 'z')))
        {
            printf("Invalid name\n");
            return 0; // invalid
        }
    }
    return 1; // valid
}

int validate_phone(char *str1)// validation by phone, it will check the contact contain only 10 dgits or not
{
    int i;

    if (str1[0] == '\0')
    {
        printf("Invalid phone number\n");
        return 0;
    }

    for (i = 0; str1[i] != '\0'; i++)
    {
        if (!(str1[i] >= '0' && str1[i] <= '9'))
        {
            printf("enter a valid numeric phone number\n");
            return 0;
        }
    }

    if (i != 10)
    {
        printf("enter 10 digit number\n");
        return 0;
    }

    return 1;
}
int validate_email(char *str2)// validation by email , it will check the formated email
{
    int atCount = 0, dotCount = 0, dotAfterAt = 0, atPos = -1;

    if (str2[0] == '\0')
    {
        printf("enter valid mail\n");
        return 0;
    }

    if (str2[0] >= '0' && str2[0] <= '9')
    {
        printf("email cannot start with a number\n");
        return 0;
    }

    for (int i = 0; str2[i] != '\0'; i++)
    {
        char c = str2[i];
        int valid = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '@' || c == '.';
        if (!valid)
        {
            printf("enter valid mail\n");
            return 0;
        }
        if (c == '@')
        {
            atCount++;
            atPos = i;
        }
        if (c == '.')
        {
            dotCount++;
            if (atPos != -1 && i > atPos)
            {
                dotAfterAt = 1;
            }
        }
    }

    if (atCount != 1)
    {
        printf("email must contain exactly one @\n");
        return 0;
    }

    if (dotCount != 1)
    {
        printf("email must contain exactly one .\n");
        return 0;
    }

    if (!dotAfterAt)
    {
        printf("enter valid mail\n");
        return 0;
    }

    return 1;
}
int search_by_name(AddressBook *addressBook)// it will search using user name
{
    char str[30];
    int count = 0;
    int index = -1;

    printf("enter name:");
    scanf(" %29[^\n]", str);
    printf("\n+------------------------------------------------------------------+");
   
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(str, addressBook->contacts[i].name) == 0)
        {
            printf("\n|  %d. | %s\t | %s\t  | %s              |" , count + 1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            count++;
            index = i;
            printf("\n+------------------------------------------------------------------+\n");

        }
    }

    if (count == 0)
    {
        return -1;
    }
    else if (count == 1)
    {
        return index;
    }
    else
    {
        printf("multiple contacts found with the same name.\n");
        
        printf("search using phone number.\n");
        return search_by_phone(addressBook);
    }
}

int search_by_phone(AddressBook *addressBook)// it will search using user phone number
{
    char str[11];

    printf("enter the phone number:");
    scanf("%10s", str);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(str, addressBook->contacts[i].phone) == 0)
        {
            printf("\ncontact found\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            return i;
        }
    }

    printf("contact not found\n");
    return -1;
}

int search_by_email(AddressBook *addressBook)// it will search using user email
{
    char str[40];
    printf("enter the email:");
    scanf("%39s", str);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(str, addressBook->contacts[i].email) == 0)
        {
            printf("\nemail found\n");
            printf("Name  : %s\n", addressBook->contacts[i].name);
            printf("Phone : %s\n", addressBook->contacts[i].phone);
            printf("Email : %s\n", addressBook->contacts[i].email);
            return i;
        }
    }

    printf("email not found\n");
    return -1;
}

void clear_input_buffer(void)// use clear main function buffer
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

