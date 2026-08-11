#include "inverted_Search.h"

extern char *filename;

int insert_at_last(Wlist **head, char *data)
{
    Wlist *new = malloc(sizeof(Wlist));
    if (new == NULL)
    {
        return FAILURE;
    }

    new->file_count = 1;
    strcpy(new->word, data);
    new->Tlink = NULL;
    new->link = NULL;

    if (update_link_table(&new) == FAILURE)
    {
        free(new);
        return FAILURE;
    }

    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Wlist *temp = *head;

    while (temp->link)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}

int update_link_table(Wlist **head)
{
    Ltable *new = malloc(sizeof(Ltable));
    if (new == NULL)
    {
        return FAILURE;
    }

    new->word_count = 1;
    strcpy(new->file_name, filename);
    new->table_link = NULL;

    (*head)->Tlink = new;

    return SUCCESS;
}