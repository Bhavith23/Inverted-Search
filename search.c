#include "header.h"

void search_database(hash_t *arr, int size)
{
    if (arr == NULL || size <= 0)
    {
        printf("ERROR: Invalid or uninitialized hash table.\n");
        return;
    }

    char word[50];
    printf("Enter the word to search: ");
    if (scanf("%49s", word) != 1)
    {
        printf("ERROR: Invalid input.\n");
        return;
    }

    /* 1) Find index based on first character */
    int index;
    if (word[0] >= 'a' && word[0] <= 'z')
        index = word[0] - 'a';
    else if (word[0] >= 'A' && word[0] <= 'Z')
        index = word[0] - 'A';
    else
        index = 26;   /* non-alphabetic bucket */

    if (index < 0 || index >= size)
    {
        printf("ERROR: Computed index out of range.\n");
        return;
    }

    /* 2) Search for word in hash index */
    main_node *t = arr[index].link;

    while(t && strcmp(t->word, word) != 0)
    {
        t = t->mainlink;
    }

    if (t == NULL)
    {
        printf("INFO: '%s' not found in database.\n", word);
        return;
    }

    /* 3) Word found → print file_count, file_name, word_count (sub_node list) */
    printf("\nSearch Result\n");
    printf("Word       : %s\n", t->word);
    printf("File count : %d\n", t->file_count);

    sub_node *stemp = t->sublink;

    if (stemp == NULL)
    {
        printf("No file information available for this word.\n");
        return;
    }

    while (stemp != NULL)
    {
        printf("  File : %-10s : %d time(s)\n",
               stemp->file_name, stemp->word_count);
        stemp = stemp->link;
    }
}
