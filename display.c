#include "header.h"
#include <stdio.h>

void display_database(hash_t *arr, int size)
{
    if (arr == NULL || size <= 0)
    {
        printf("ERROR: Invalid or uninitialized hash table.\n");
        return;
    }

    int is_empty = 1;


    // Traverse all hash indices
    for (int i = 0; i < size; i++)
    {
        main_node *mtemp = arr[i].link;

        if (mtemp == NULL)
            continue; // skip empty index

        is_empty = 0;

        // For each word in this hash index
        while (mtemp != NULL)
        {
            printf("[%d]   %-10s %d file(s)  :", i, mtemp->word, mtemp->file_count);

            sub_node *stemp = mtemp->sublink;

            // Traverse file list for the word
            while (stemp != NULL)
            {
                printf("  File : %-10s :  %d time(s)  :", stemp->file_name, stemp->word_count);
                stemp = stemp->link;
            }

            printf(" -> NULL\n"); // End of that word's chain
            mtemp = mtemp->mainlink;
        }
    }

    if (is_empty)
        printf("INFO: Database is empty.\n");
}
