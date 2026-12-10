#include <stdio.h>
#include<stdlib.h>
#include "contact.h"
#include "file.h"

int main() {
    int choice,sortChoice,ch;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and exit\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice)!=1)
        {
            printf("Invalid input,Try again\n");
            while((ch=getchar())!='\n' && ch!=EOF);
            continue;
        }
        ch=getchar();
        if(ch != '\n' && ch!=EOF)
        {
            printf("Invalid input,Try again\n");
            while((ch=getchar())!='\n' && ch!=EOF);
            continue;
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
                //listContacts(&addressBook,sortChoice);
                printf("\nSort contacts by:\n");
                printf("1. Name\n");
                printf("2. Phone\n");
                printf("3. Email\n");
                printf("Enter your choice: ");
                if(scanf("%d", &sortChoice)!=1)
                {
                    printf("Invalid input\n");
                    while((ch=getchar())!='\n' && ch!=EOF);
                    continue;
                }
                ch=getchar();
                if(ch != '\n' && ch!=EOF)
                {
                    printf("Invalid input\n");
                    while((ch=getchar())!='\n' && ch!=EOF);
                    continue;
                }

                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                printf("Saving and Exiting...\n");
                saveAndExit(&addressBook);
                break;
            case 7:
            //exit from function
                exit(EXIT_SUCCESS);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);
    
       return 0;
}

