#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortCriteria) // for listing contacts based on name,number,email
{
    Contact temp;
    for(int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(int j = i + 1; j < addressBook->contactCount; j++)   // 2 loops for finding duplicate name
        {
            if(sortCriteria == 1)
            {
                if(strcasecmp(addressBook->contacts[i].name,addressBook->contacts[j].name) > 0)
                {
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }

            else if(sortCriteria == 2)
            {
                if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone) > 0)
                {
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }

            else if(sortCriteria == 3)
            {
                if(strcasecmp(addressBook->contacts[i].email,addressBook->contacts[j].email) > 0)
                {
                    temp = addressBook->contacts[i];
                    addressBook->contacts[i] = addressBook->contacts[j];
                    addressBook->contacts[j] = temp;
                }
            }
            else
            {
                printf("Invalid input\n");
                return;
            }
        }
    }

    printf("\n%-20s  %-10s  %s\n","Name","Phone no:","Email Id");

    for(int i = 0; i < addressBook->contactCount; i++)
    {
        display(&addressBook->contacts[i]);
    }
}

void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    
    //Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) // to save and exit from the process
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook) //to create a new contact
{
	/* Define the logic to create a Contacts */
    char ch;
    if(addressBook->contactCount<MAX_CONTACTS)
    {
        name:
        printf("Enter the name:\n");
        scanf(" %[^\n]",addressBook->contacts[addressBook -> contactCount].name);

        if(strlen(addressBook->contacts[addressBook -> contactCount].name)>49)
        {
            printf("Invalid input,Input is too long.\n");
            goto name;
        }
        int ret=validatename(addressBook->contacts[addressBook -> contactCount].name);
        if(ret==0)
        {
            printf("Please enter a valid name\n");
            goto name;
        }
        

        num:
        printf("Enter the mobile no:\n");
        scanf("%s",addressBook->contacts[addressBook -> contactCount].phone);
        if(strlen(addressBook->contacts[addressBook -> contactCount].phone)>11)
        {
            printf("Invalid input,Input is too long.\n");
            goto num;
        }
        int ret1=validatenum(addressBook->contacts[addressBook -> contactCount].phone);
        if(ret1==0)
        {
            printf("Enter a valid number\n");
            goto num;
        }
        else
        {
            if(isnumunique(addressBook->contacts[addressBook->contactCount].phone,addressBook)==0)
            {
                printf("The number already exists\n");
                goto num;
            }           
        }

        email:
        printf("Enter the mail ID:");
        scanf("%s",addressBook->contacts[addressBook -> contactCount].email);
        if(strlen(addressBook->contacts[addressBook -> contactCount].email)>49)
        {
            printf("Invalid input,Input is too long.\n");
            goto email;
        }
        int ret2=validateemail(addressBook->contacts[addressBook->contactCount].email);
        if(ret2==0)
        {
            printf("Enter a valid email ID\n");
            goto email;
        }
        else
        {
            if(isemailuniq(addressBook->contacts[addressBook->contactCount].email,addressBook)==0)
            {
                printf("The email already exists\n");
                goto email;
            }

        }
    }

    if(addressBook->contactCount < MAX_CONTACTS)
    {
        addressBook->contactCount++;
    }
    else
    {
        printf("Address book is full\n");
    }
}

int searchContact(AddressBook *addressBook) // for searching a contacts by name or mobile or email
{
    /* Define the logic for search */
    char ch;
    int choice;
    int flag=0;
    char name[50];
    char phone[14];
    char email[50];

    printf("\nSearch Contact By:\n");
    printf("1. Name\n");
    printf("2. Phone Number\n");
    printf("3. Email ID\n");
    printf("Enter your choice: ");
    if(scanf("%d", &choice)!=1)
    {
        printf("Invalid input,Try again\n");
        while((ch=getchar())!='\n' && ch!=EOF);
        return 0;
    }
    ch=getchar();
    if(ch != '\n' && ch!=EOF)
    {
        printf("Invalid input,Try again\n");
        while((ch=getchar())!='\n' && ch!=EOF);
        return 0;
    }

    switch (choice)
    {
        case 1:
            printf("Enter the name: ");
            if(fgets(name,49,stdin) != NULL)
            {
                if(strchr(name,'\n')==NULL)
                {
                    printf("Invalid input,Input is too long.\n");
                    while((ch=getchar())!='\n' && ch!=EOF);
                    return 0;
                }
                *(strchr(name,'\n'))='\0';
            }
            else
                return 0;
            

            if (validatename(name) == 0)
            {
                printf("Invalid input,Name is not valid\n");
                return 0;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strncasecmp(addressBook->contacts[i].name, name,strlen(name)) == 0)
                {
                    printf("\nContact Found:\n");
                    printf("%d. ",i+1);
                    display(&addressBook->contacts[i]);
                    flag=1;
                }
            }
            if(flag==1)
            {
                return 1;
            }
            printf("Contact not found\n");
            return 0;
            break;

        case 2:
            printf("Enter the phone number: ");
            if(fgets(phone,14,stdin) != NULL)
            {
                if(strchr(phone,'\n')==NULL)
                {
                    printf("Invalid input,Input is too long.\n");
                    while((ch=getchar())!='\n' && ch!=EOF);
                    return 0;
                }
                *(strchr(phone,'\n'))='\0';
            }
            else
                return 0;

            if (validatenum(phone) == 0)
            {
                printf("Enter a valid number\n");
                return 0;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strncmp(addressBook->contacts[i].phone, phone,strlen(phone)) == 0)
                {
                    printf("\nContact Found:\n");
                    printf("%d. ",i+1);
                    display(&addressBook->contacts[i]);
                    flag=1;
                }
            }
            if(flag==1)
            {
                return 1;
            }
            printf("Contact not found\n");
            return 0;
            break;

        case 3:
            printf("Enter the email ID: ");
            if(fgets(email,49,stdin) != NULL)
            {
                if(strchr(email,'\n')==NULL)
                {
                    printf("Invalid input,Input is too long.\n");
                    while((ch=getchar())!='\n' && ch!=EOF);
                    return 0;
                }
                *(strchr(email,'\n'))='\0';
            }
            else
                return 0;

            if (validateemail(email) == 0)
            {
                printf("Enter a valid email ID\n");
                return 0;
            }

            for (int i = 0; i < addressBook->contactCount; i++)
            {
                if (strncasecmp(addressBook->contacts[i].email, email,strlen(email)) == 0)
                {
                    printf("\nContact Found:\n");
                    printf("%d. ",i+1);
                    display(&addressBook->contacts[i]);
                    flag=1;
                }
            }
            if(flag==1)
            {
                return 1;
            }
            printf("Contact not found\n");
            return 0;
            break;

        default:
            printf("Invalid choice\n");
    }
}


void editContact(AddressBook *addressBook) // To edit the name or number or email of a contact
{
	/* Define the logic for Editcontact */
    char ch;
    if(searchContact(addressBook)==0)
        return;
    int index;
    label:
    printf("Enter the index of the contact to edit:");
    if(scanf("%d", &index)!=1)
    {
        printf("Inavlid input,Try again\n");
        while((ch=getchar())!='\n' && ch!=EOF);
        goto label;
    }
    ch=getchar();
    if(ch != '\n' && ch!=EOF)
    {
        printf("Inavlid input,Try again\n");
        while((ch=getchar())!='\n' && ch!=EOF);
        goto label;
    }
    if(index>=1 && index<=addressBook->contactCount)
    {
        int edit;
        labeledit:
        printf("1.Edit name:\n");
        printf("2.Edit number:\n");
        printf("3.Edit mail ID:\n");
        if(scanf("%d", &edit)!=1)
        {
            printf("Inavlid input,Try again\n");
            while((ch=getchar())!='\n' && ch!=EOF);
            goto labeledit;
        }
        ch=getchar();
        if(ch != '\n' && ch!=EOF)
        {
            printf("Inavlid input,Try again\n");
            while((ch=getchar())!='\n' && ch!=EOF);
            goto labeledit;
        }

        switch(edit)
        {
            case 1:
            {
                char name[50];
                nameedit:
                printf("Enter the name:");
                if(fgets(name,49,stdin) != NULL)
                {
                    if(strchr(name,'\n')==NULL)
                    {
                        printf("Invalid input,Input is too long.\n");
                        while((ch=getchar())!='\n' && ch!=EOF);
                        goto nameedit;
                    }
                    *(strchr(name,'\n'))='\0';
                }
                else
                    goto nameedit;

                if(validatename(name)==0)
                {
                    printf("Invalid name, Try again\n");
                    goto nameedit;
                }
                else
                {
                    strcpy(addressBook->contacts[index-1].name,name);
                    printf("Name is updated\n");
                }    
                break;
            }    
            case 2:
            {
                char phone[20];
                phoneedit:
                printf("Enter the number:");
                if(fgets(phone,14,stdin) != NULL)
                {
                    if(strchr(phone,'\n')==NULL)
                    {
                        printf("Invalid input,Input is too long.\n");
                        while((ch=getchar())!='\n' && ch!=EOF);
                        goto phoneedit;
                    }
                    *(strchr(phone,'\n'))='\0';
                }
                else
                    goto phoneedit;

                if(validatenum(phone)==0)
                {
                    printf("Invalid number\n");
                    goto phoneedit;
                }
                else if(isnumunique(phone,addressBook)==0)
                {
                    printf("This number already exists\n");
                    goto phoneedit;
                }
                else
                {
                    strcpy(addressBook->contacts[index-1].phone,phone);
                    printf("Number is updated\n");
                }

                break;
            }

            case 3:
            {
                char email[50];
                emailedit:
                printf("Enter the mail:");
                if(fgets(email,49,stdin) != NULL)
                {
                    if(strchr(email,'\n')==NULL)
                    {
                        printf("Invalid input,Input is too long.\n");
                        while((ch=getchar())!='\n' && ch!=EOF);
                        goto emailedit;
                    }
                    *(strchr(email,'\n'))='\0';
                }
                else
                    goto emailedit;

                if(validateemail(email)==0)
                {
                    printf("Invalid email ID\n");
                    goto emailedit;
                }
                else if(isemailuniq(email,addressBook)==0)
                {
                    printf("This email already exists\n");
                    goto emailedit;
                }
                else
                {
                    strcpy(addressBook->contacts[index-1].email,email);
                    printf("Email updated successfully\n");
                }

                break;
            }

            default:
                printf("Invalid,Try again\n");

        }

    }
    else
    {
        printf("Invalid,Try again\n");
    }



    
}

void deleteContact(AddressBook *addressBook) // To delete a contact
{
    char ch;
    if(searchContact(addressBook)==0)
        return;
    int index;
    labeldelete:
    printf("Enter the index of the contact to delete:\n");
    if(scanf("%d", &index)!=1)
    {
        printf("Inavlid input,Try again\n");
        while((ch=getchar())!='\n' && ch!=EOF);
        goto labeldelete;
    }
    ch=getchar();
    if(ch != '\n' && ch!=EOF)
    {
        printf("Inavlid input,Try again\n");
        while((ch=getchar())!='\n' && ch!=EOF);
        goto labeldelete;
    }

    
    if(index>=1 && index<=addressBook->contactCount)
    {
        for(int i=index;i<addressBook->contactCount;i++)
        {
            strcpy(addressBook->contacts[i-1].name,addressBook->contacts[i].name);
            strcpy(addressBook->contacts[i-1].phone,addressBook->contacts[i].phone);
            strcpy(addressBook->contacts[i-1].email,addressBook->contacts[i].email);
        }
        addressBook->contactCount--;
        printf("Contact successfully deleted\n");
    }
    else
    {
        printf("Invalid,Try again\n");  
        goto labeldelete;
    }      
    
    
}

int validatename(char *name)  // for validating the name entered by the user
{
    while(*name != '\0')
    {
        if(*name>='a' && *name<='z' || *name>='A' && *name<='Z' || *name==' ')
        {
            name++;
        }
        else
        {
            return 0;
        }      
    } 
    return 1;   
}

int validatenum(char *num) // for validating the number entered by the user
{
    while(*num !='\0')
    {
        if(*num>='0' && *num<='9')
            num++;
        else
            return 0;    
    }
    return 1;
}

int isnumunique(char *num,AddressBook *addressBook) // To check whether the number entered by user is unique or not
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,num)==0)
            return 0;
    }    
    return 1;
}

int validateemail(char *email) // for validating the email entered by the user
{
    int at=0,dot=0,alpha=0,length=0;
    int atpos=-1,dotpos=-1;

    char *ptr=email;
    while(*ptr != '\0')
    {
        if(*ptr>='a' && *ptr<='z')
        {
            alpha=1;
        }
        if(*ptr=='@')
        {
            at++;
            atpos=length;
        }
        if(*ptr=='.')
        {
            dot++;
            dotpos=length;
        }
        ptr++;
        length++;
    }
    if(alpha==0)
        return 0;
    if(at==0||dot==0)
        return 0;
    if(atpos==0 || atpos==length-1)
        return 0;
    if(dotpos==0 || dotpos==length)
        return 0;
    if(atpos>dotpos)
        return 0;
    if(dotpos==atpos+1)
        return 0;
    if(!((email[atpos-1]>='a' && email[atpos-1]<='z') || (email[atpos-1]>='0' && email[atpos-1]<='9')))
        return 0;
    if(!((email[atpos+1]>='a' && email[atpos+1]<='z') || (email[atpos+1]>='0' && email[atpos+1]<='9')))
        return 0;
    return 1;

}

int isemailuniq(char *email,AddressBook *addressBook) // To check whether the email entered by user is unique or not
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].email,email)==0)
            return 0;
    }
    return 1;

}

void display(Contact *contact) // For displaying of contact.
{
    printf("%-20s  %s  %s\n",contact->name,contact->phone,contact->email);     
}
