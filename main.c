// #include "contact.h"
// #include "contact.c"
// #include "dummy_contact.c"

// int main()
// {

//     int choice;
//     int i = 0;
//     AddressBook A1;
//     AddressBook *ptr = &A1;

//     // to initialize dummycontact to contact array
//     if(!i){
//     initialize(ptr);
//     i++;
//     }
   

//     // all function calls should be inside the main
//     do
//     {
//         printf("--------------------------------------------------\n");
//         printf("0. Load contact\n");
//         printf("1. Create contact\n");
//         printf("2. Search contact\n");
//         printf("3. Edit contact\n");
//         printf("4. Delete contact\n");
//         printf("5. View contact\n");
//         printf("6. Save contact\n");
//         printf("7. exit\n");
//         printf("--------------------------------------------------\n");
//         printf("enter the choice : ");
//         scanf("%d", &choice);
//         switch (choice)
//         {
//         case 0: //Load contact first
//             printf("selected Load contact \n");
//             loadContact(ptr);
//             break;
//         case 1: // create contact
//             printf("selected create contact\n");
//             createContact(ptr);
//             break;
//         case 2:
//             printf("selected search contact\n");
//             searchContact(ptr);
//             break;
//         case 3:
//             printf("selected Edit contact\n");
//             editContact(ptr);
//             break;
//         case 4:
//             printf("selected Delete contact\n");
//             deleteContact(ptr);
//             break;
//         case 5:
//             printf("selected list contact\n");
//             listContacts(ptr);
//             break;
//         case 6: 
//             saveContact(ptr);
//             break;
//         case 7: //exit
//             return 0;

//         default:
//             break;
//         }
//     } while (choice != 7);
// }




#include <stdio.h>
#include <stdlib.h>
#include "contact.h"  // Only include header file
#include "contact.c"
#include "dummy_contact.c"

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    AddressBook A1;
    AddressBook *ptr = &A1;
    
    // Initialize with dummy contacts
    initialize(ptr);

    int choice;
    do {
        printf("\n--------------------------------------------------\n");
        printf("0. Load contact\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. View contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("--------------------------------------------------\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();  // Clear any extra input

        switch (choice) {
            case 0:
                printf("Loading contacts...\n");
                if (loadContact(ptr) != 0) {
                    printf("Failed to load contacts!\n");
                }
                break;
                
            case 1:
                printf("Creating new contact...\n");
                if (createContact(ptr) != 0) {
                    printf("Failed to create contact!\n");
                }
                break;
                
            case 2:
                searchContact(ptr);
                break;
                
            case 3:
                editContact(ptr);
                break;
                
            case 4:
                deleteContact(ptr);
                break;
                
            case 5:
                listContacts(ptr);
                break;
                
            case 6:
                if (saveContact(ptr) != 0) {
                    printf("Failed to save contacts!\n");
                }
                break;
                
            case 7:
                printf("Exiting...\n");
                return 0;
                
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (1);  // Infinite loop (exit via case 7)

    return 0;
}