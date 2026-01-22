#include "contact.h"

void listContacts(AddressBook *addressBook)
{
    // print all contacts from address book
    printf("Contacts details \n");
    printf("S.no\tName\tPhone\tEmail\n");
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("%s\t %s\t %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
}

void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    // To initialize dummycontact
    populateContact(addressBook);
}


int createContact(AddressBook *addressBook)
{
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Contact list is full!\n");
        return FAILURE;
    }

    printf("Enter name: ");
    fgets(addressBook->contacts[addressBook->contactCount].name, sizeof(addressBook->contacts[addressBook->contactCount].name), stdin);
    addressBook->contacts[addressBook->contactCount].name[strcspn(addressBook->contacts[addressBook->contactCount].name, "\n")] = '\0';

    printf("Enter Phone number: ");
    fgets(addressBook->contacts[addressBook->contactCount].phone, sizeof(addressBook->contacts[addressBook->contactCount].phone), stdin);
    addressBook->contacts[addressBook->contactCount].phone[strcspn(addressBook->contacts[addressBook->contactCount].phone, "\n")] = '\0';

    printf("Enter email ID: ");
    fgets(addressBook->contacts[addressBook->contactCount].email, sizeof(addressBook->contacts[addressBook->contactCount].email), stdin);
    addressBook->contacts[addressBook->contactCount].email[strcspn(addressBook->contacts[addressBook->contactCount].email, "\n")] = '\0';

    addressBook->contactCount++;

    printf("Contact added successfully!\n");
    return SUCCESS;
}


void searchContact(AddressBook *addressBook)
{

    int index = tempSearchContact(addressBook);
    if (index < 0)
    {
        printf("! Detail not found !\n");
        return;
    }
    printf("\n--------------------------------------------------------------\n");
    printf("%s\t%s\t%s\t%s\n", "S.no.", "Name", "Phone no.", "email ID");
    printf("\n--------------------------------------------------------------\n");
    printf("%d\t%s\t%s\t%s\n", index, addressBook->contacts[index].name, addressBook->contacts[index].phone, addressBook->contacts[index].email);
}

void editContact(AddressBook *addressBook)
{
    int index = tempSearchContact(addressBook);
    int opt;
    char tempPhone[20];
    char tempName[50];
    char tempMail[20];
    if (index < 0)
    {
        printf("! Detail not found !\n");
        return;
    }
    printf("Edit details of \n");
    printf("1. Name \n");
    printf("2. Phone no.\n");
    printf("3. email ID\n");
    printf("enter the choice : ");
    scanf("%d", &opt);
    getchar();
    switch (opt)
    {
    case 1:

        printf("enter the name : ");
        fgets(tempName, 50 , stdin);
        tempName[strcspn(tempName , "\n")] = '\0';
        strcpy(addressBook->contacts[index].name, tempName);
        printf("Name updated successfully !\n");
        break;
    case 2:

        printf("enter the phone no. : ");
        fgets(tempPhone, 50 , stdin);
        tempPhone[strcspn(tempPhone, "\n")] = '\0';
        strcpy(addressBook->contacts[index].phone, tempPhone);
        printf("Phone no. updated successfully !\n");
        break;
    case 3:

        printf("enter the Email ID : ");
        fgets(tempMail, 50 , stdin);
        tempMail[strcspn(tempMail, "\n")] = '\0';
        strcpy(addressBook->contacts[index].email, tempMail);
        printf("email ID updated successfully !\n");
        break;

    default:
        break;
    }
}

void deleteContact(AddressBook *addressBook)
{
    int index = tempSearchContact(addressBook);
    // int k = index;
    for (int i = index; i < addressBook->contactCount; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i+1];
    }
    addressBook->contactCount--;
    printf("Details deleted successfully !\n");
}

int saveContact(AddressBook *addressBook) {
    // Validate input
    if (addressBook == NULL) {
        fprintf(stderr, "Error: Null address book pointer\n");
        return FAILURE;
    }

    // Open file with error checking
    FILE *file = fopen("contact.csv", "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return FAILURE;
    }

    // Write contact count
    if (fprintf(file, "%d\n", addressBook->contactCount) < 0) {
        perror("Error writing contact count");
        fclose(file);
        return FAILURE;
    }

    // Write each contact
    for (int i = 0; i < addressBook->contactCount; i++) {
        int written = fprintf(file, "%s,%s,%s\n", 
                            addressBook->contacts[i].name,
                            addressBook->contacts[i].phone,
                            addressBook->contacts[i].email);
        
        if (written < 0) {
            perror("Error writing contact data");
            break;
        }
    }

    // Close file and check for errors
    if (fclose(file) == EOF) {
        perror("Error closing file");
        return FAILURE;
    }

    printf("Contacts saved successfully (%d contacts)\n", addressBook->contactCount);
    return SUCCESS;
}

int loadContact(AddressBook *addressBook){
    
      //open a file 
      FILE *file = fopen("contact.csv", "r");
      
      if(file == NULL){
          perror("Error opening file");
          return FAILURE;
      }
     
      //reading contact count from file
        // Read contact count
    if (fscanf(file, "%d\n", &addressBook->contactCount) != 1) {
        printf("Error reading contact count\n");
        fclose(file);
        return FAILURE;
    }
      
      //reading addressbook details from file
      for (int i = 0; i < addressBook->contactCount; i++) {
        if (fscanf(file, "%49[^,],%14[^,],%49[^\n]\n",
                  addressBook->contacts[i].name,
                  addressBook->contacts[i].phone,
                  addressBook->contacts[i].email) != 3) {
            printf("Error reading contact #%d\n", i+1);
            addressBook->contactCount = i; // Adjust count to successful reads
            break;
        }
            // Optional: Trim newlines if they exist
            addressBook->contacts[i].name[strcspn(addressBook->contacts[i].name, "\n")] = '\0';
            addressBook->contacts[i].email[strcspn(addressBook->contacts[i].email, "\n")] = '\0';
        }
      //  fclose(file);
        printf("Successfully loaded %d contacts\n", addressBook->contactCount);
        return SUCCESS;

}
int tempSearchContact(AddressBook *addressBook)
{
    int opt;
    char tempVar[50];
    int index = -1;
    printf("Search contact by: ");
    printf("\n 1. Back ");
    printf("\n 2. Name ");
    printf("\n 3. Phone no. ");
    printf("\n 4. Email ID ");
    printf("\n Please select an option : ");
    scanf("%d", &opt);
    while(getchar()!= '\n');

    switch (opt)
    {
    case 1:
        break;
    case 2:
        printf(" enter the name : ");
        fgets(tempVar,50,stdin);
        tempVar[strcspn(tempVar,"\n")] = '\0';
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            // printf("flag = %d ",flag);
            if (strcmp(tempVar, addressBook->contacts[i].name) == 0)
            {
                index = i;
                break;
            }
        }
        break;

    case 3:
        printf(" enter the Phone no.");
        fgets(tempVar,50,stdin);
        tempVar[strcspn(tempVar,"\n")] = '\0';
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            // printf("flag = %d ",flag);
            if (strcmp(tempVar, addressBook->contacts[i].phone) == 0)
            {
                index = i;
            }
        }
        break;

    case 4:
        printf(" enter the Email ID ");
        fgets(tempVar,50,stdin);
        tempVar[strcspn(tempVar,"\n")] = '\0';
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            // printf("flag = %d ",flag);
            if (strcmp(tempVar, addressBook->contacts[i].email) == 0)
            {
                index = i;
            }
        }
        break;

    default:
        break;
    }

    return index;
}