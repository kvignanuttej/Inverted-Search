#include "inverted_Search.h"

int update_database(Wlist *head[], Flist **f_head)
{
    char file_name[FNAME_SIZE];

    printf("Enter the filename to update the database: ");
    scanf("%s", file_name);

    /* Check whether file is available */
    FILE *fptr = fopen(file_name, "r");
    if (fptr == NULL)
    {
        printf("ERROR: %s file is not available\n", file_name);
        return FAILURE;
    }

    /* Check whether file is empty */
    fseek(fptr, 0, SEEK_END);

    if (ftell(fptr) == 0)
    {
        printf("ERROR: %s file is empty\n", file_name);
        fclose(fptr);
        return FAILURE;
    }

    fclose(fptr);

    /* Check whether file is already present */
    Flist *temp = *f_head;

    while (temp)
    {
        if (strcmp(temp->file_name, file_name) == 0)
        {
            printf("ERROR: %s file is already updated in database\n", file_name);
            return FAILURE;
        }

        temp = temp->link;
    }

    /* Add the file into file linked list */
    if (to_create_list_of_files(f_head, file_name) == FAILURE)
    {
        printf("ERROR: Unable to update file list\n");
        return FAILURE;
    }

    /* Traverse to the newly inserted node */
    temp = *f_head;

    while (temp->link)
    {
        temp = temp->link;
    }

    /* Update the hash table using only this file */
    if (create_database(temp, head) == FAILURE)
    {
        return FAILURE;
    }

    return SUCCESS;
}