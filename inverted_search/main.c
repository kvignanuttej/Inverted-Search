#include "inverted_Search.h"

int main(int argc, char *argv[])
{
    if(argc < 2){
        printf("Enter valid number of arguments\n");
        printf("./inverted.exe file1.txt file2.txt file3.txt ......\n");
        return 0;
    }
    //create a linked list to store the file names and their corresponding word counts
    Flist *f_head = NULL;
    Wlist *head[27] ={NULL};

    //validation of CLA
    file_validation_n_file_list(&f_head, argv);
    if(f_head == NULL)
    {
        printf("No files have been added to the file linked list\n");
        printf("Hence the process got terminated\n");
        return 1;
    }

    //Display the menu
    while(1){
    printf("\n");
    printf("=========================================\n");
    printf("        INVERTED SEARCH MENU\n");
    printf("=========================================\n");
    printf("1. Create Database\n");
    printf("2. Display Database\n");
    printf("3. Search Database\n");
    printf("4. Update Database\n");
    printf("5. Save Database\n");
    printf("6. Exit\n");
    printf("=========================================\n");
    int choice;
    printf("Enter a choice : ");
    scanf("%d",&choice);
    switch(choice){
        case 1:
            if(create_database(f_head, head) == SUCCESS){
                printf("Database Created Successfully\n");
            }
            else{
                printf("\nERROR: Failed to create the database\n");
            }
            break;
        case 2:
            display_database(head);
            break;
        case 4:
            if(update_database(head, &f_head) == SUCCESS){
                printf("Database updated Successfully.\n");
            }else{
                printf("ERROR: Failed to updated database\n");
            }
            break;
        case 3:
            char word[WORD_SIZE];
            //read the word from user
            printf("Enter the word to search: ");
            scanf(" %[^\n]",word);
            int index = tolower(word[0]) - 'a';
            if(search_database(head[index], word) == SUCCESS){
                printf("Search completed successfully.\n");
            }
            else{
                printf("Word not found in the database\n");
            }
            break;
        case 5:
            save_database(head);
            printf("Database saved Successfully!\n");
            break;
        case 6:
            return 0;
        default:
            break;
    }
}

}