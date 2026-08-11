#include "inverted_Search.h"

char *filename;

int create_database(Flist *f_head, Wlist *head[])
{
    Flist *temp = f_head;
    while (temp)
    {
        if (read_datafile(head, temp->file_name) == FAILURE)
        {
            printf("Error: Failed to access the contents in the file %s\n", temp->file_name);
            return FAILURE;
        }
        temp = temp->link;
    }
    return SUCCESS;
}

int read_datafile(Wlist *head[], char *file_name)
{
    FILE *fptr = fopen(file_name, "r");
    if (fptr == NULL)
    {
        return FAILURE;
    }
    char word[WORD_SIZE];
    filename = file_name;
    while (fscanf(fptr, "%s", word) != EOF)
    {
        int flag = 1;
        int index = tolower(word[0]) % 'a';
        if (!(index >= 0 && index <= 25))
        {
            index = 26;
        }
        if (head[index] != NULL)
        {
            Wlist *temp = head[index];
            while (temp)
            {
                if (!strcmp(temp->word, word))
                {
                    if (update_word_count(&temp, file_name) == SUCCESS)
                    {
                        flag = 0;
                        break;
                    }
                    else
                    {
                        fclose(fptr);
                        return FAILURE;
                    }
                }

                temp = temp->link;
            }
        }
        if (flag)
        {
            if (insert_at_last(&head[index], word) == FAILURE)
            {
                fclose(fptr);
                return FAILURE;
            }
        }
    }
    fclose(fptr);
    return SUCCESS;
}

int update_word_count(Wlist **head, char *filename)
{
    Ltable *temp = (*head)->Tlink;
    while (temp)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            temp->word_count++;
            return SUCCESS;
        }
        temp = temp->table_link;
    }
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
    {
        return FAILURE;
    }
    new->word_count = 1;
    strcpy(new->file_name, filename);
    new->table_link = NULL;
    temp = (*head)->Tlink;
    if (temp == NULL)
    {
        (*head)->Tlink = new;
        (*head)->file_count++;
        return SUCCESS;
    }
    while (temp->table_link)
    {
        temp = temp->table_link;
    }
    temp->table_link = new;
    (*head)->file_count++;
    return SUCCESS;
}