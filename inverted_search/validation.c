#include "inverted_Search.h"

void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    int i = 1, empty;
    while(argv[i] != NULL)
    {
        empty = isFileEmpty(argv[i]);
        if(empty == FILE_NOTAVAILABLE)
        {
            printf("File %s is not available\n",argv[i]);
            printf("Hence the file %s is not being added to the database\n",argv[i]);
            i++;
            continue;
        }
        else if(empty == FILE_EMPTY)
        {
            printf("File %s is empty\n",argv[i]);
            printf("Hence the file %s is not being added to the database\n",argv[i]);
            i++;
            continue;
        }
        else
        {
            int ret_val = to_create_list_of_files(f_head, argv[i]);
            if(ret_val == SUCCESS)
            {
                printf("Successfully inserted %s file into the file Linked list\n", argv[i]);
                i++;
            }
            else if(ret_val == REPEATATION)
            {
                printf("File %s is already present in the linked list, So it will not be added.\n", argv[i]);
                return;
            }
            else
            {
                printf("Unexpected error\n");
                return;
            }
        }
    }
}

//Function to check if the file is present and it is empty or not.
int isFileEmpty(char *filename)
{
    FILE *fptr = fopen(filename, "r");
    if(fptr == NULL)
    {
        if(errno == ENOENT)
        {
            return FILE_NOTAVAILABLE;
        }
    }
    fseek(fptr, 0, SEEK_END);
    if(ftell(fptr) == 0)
    {
        return FILE_EMPTY;
    }
}

//function to create file linked list
int to_create_list_of_files(Flist **head, char *file_name)
{
    Flist *new = malloc(sizeof(Flist));
    if (new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->file_name, file_name);
    new->link = NULL;

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Flist *temp = *head;

    while (temp->link)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}