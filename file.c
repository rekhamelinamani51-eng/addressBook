#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {// 
    FILE *fp=fopen("contact.csv","w");
    fprintf(fp,"#%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
  
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen("contact.csv", "r");   // 
    if (fp == NULL) {
        printf("file cannot open.\n");
        return;
    }
    int count = 0;

    if (fscanf(fp, "#%d\n", &count) != 1) {
        fclose(fp);
        return;
    }

    for (int i = 0; i < count; i++) {
        if (fscanf(fp, "%[^,],%[^,],%[^\n]\n",
                    addressBook->contacts[i].name,
                    addressBook->contacts[i].phone,
                    addressBook->contacts[i].email) != 3) {
            break;
        }
    }

    addressBook->contactCount = count;   // need to restore this!
    fclose(fp);
}