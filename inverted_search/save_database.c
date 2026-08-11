#include "inverted_Search.h"

int save_database(Wlist *head[])
{
    
    FILE *fptr = fopen("database.txt", "w");
    if (fptr == NULL)
    {
        printf("ERROR: Unable to open file %s\n", "database.txt");
        return FAILURE;
    }
    int empty = 1;
    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            empty = 0;

            if (write_databasefile(head[i], fptr, i) == FAILURE)
            {
                fclose(fptr);
                return FAILURE;
            }
        }
    }

    if(empty)
    {
        fclose(fptr);
        printf("Database is empty.\n");
        return FAILURE;
    }
    fclose(fptr);

    printf("Database saved Successfully into %s.\n", "database.txt");

    return SUCCESS;
}

int write_databasefile(Wlist *head, FILE *fptr, int index)
{
    while (head)
    {
        /* Write hash index, word and file count */
        fprintf(fptr, "#%d;%s;%d;", index, head->word, head->file_count);
        Ltable *temp = head->Tlink;
        /* Write file details */
        while (temp)
        {
            fprintf(fptr, "%s;%d", temp->file_name, temp->word_count);
            if (temp->table_link != NULL)
            {
                fprintf(fptr, ";");
            }
            temp = temp->table_link;
        }
        fprintf(fptr, "#\n");

        head = head->link;
    }
    return SUCCESS;
}