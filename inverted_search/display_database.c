#include "inverted_Search.h"

void display_database(Wlist *head[])
{
    printf("\n");
    printf("\t\t\t\tINVERTED SEARCH DATABASE\n");
    printf("====================================================================================================================\n");
    printf("| %-3s | %-20s | %-10s | %-30s | %-10s |\n",
            "Idx", "Word", "File Count", "File Name", "Word Count");
    printf("====================================================================================================================\n");

    int empty = 1;

    for (int i = 0; i < 27; i++)
    {
        if (head[i] == NULL)
        {
            continue;
        }
        empty = 0;
        Wlist *wtemp = head[i];

        while (wtemp)
        {
            int first = 1;
            Ltable *ltemp = wtemp->Tlink;
            while (ltemp)
            {
                if (first)
                {
                    printf("| %-3d | %-20s | %-10d | %-30s | %-10d |\n", i, wtemp->word, wtemp->file_count, ltemp->file_name, ltemp->word_count);
                    first = 0;
                }
                else
                {
                    printf("| %-3s | %-20s | %-10s | %-30s | %-10d |\n", "", "", "", ltemp->file_name, ltemp->word_count);
                }
                ltemp = ltemp->table_link;
            }
            printf("--------------------------------------------------------------------------------------------------------------------\n");
            wtemp = wtemp->link;
        }
    }
    if (empty)
    {
        printf("\n\t\tDatabase is empty.\n");
    }
    printf("====================================================================================================================\n");
}