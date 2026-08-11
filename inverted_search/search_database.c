#include "inverted_Search.h"

int search_database(Wlist *head, char *word)
{
    //check the list empty or not
    if(head == NULL)
    {
        printf("Word \"%s\" not found in database.\n", word);
        return FAILURE;
    }
    while(head)
    {
        //compare the node word with the input word
        if(strcmp(head -> word, word) == 0)
        {
            printf("\n");
            printf("Word %s is present in %d files\n", head -> word, head -> file_count);
            Ltable *Thead = head -> Tlink;
            while(Thead)
            {
                printf("\n");
                printf("File Name : %-20s Word Count : %d\n", Thead->file_name, Thead->word_count);
                Thead = Thead -> table_link;
            }
            printf("\n");
            return SUCCESS;
        }
        head = head -> link;
    }
    return FAILURE;
}