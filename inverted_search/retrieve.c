#include "inverted_Search.h"

int retrieve_database(Wlist *head[]){
    FILE *fptr = fopen("database.txt","r");
    if(fptr == NULL){
        printf("ERROR: Database file not found\n");
        return FAILURE;
    }
    
}