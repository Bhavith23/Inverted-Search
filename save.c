#include "header.h"

static int validate_backup_name(const char *fname)
{
    int dot_count = 0;
    const char *dot = NULL;

    /* Count dots and remember last dot position */
    for (int i = 0; fname[i] != '\0'; i++)
    {
        if (fname[i] == '.')
        {
            dot_count++;
            dot = &fname[i];
        }
    }

    /* Must have exactly 1 dot */
    if (dot_count != 1)
        return FAILURE;

    /* That one dot must be before "txt" */
    if (dot == fname)               /* filename cannot start with '.' */
        return FAILURE;

    if (strcmp(dot, ".txt") != 0)   /* extension must be exactly .txt */
        return FAILURE;

    return SUCCESS;
}


void Save_DB(char *fname, hash_t *HT_arr)
{
    /* validate backup file name */
    if (validate_backup_name(fname) == FAILURE)
    {
        printf("ERROR: Invalid backup file name -> %s\n", fname);
        printf("Backup file must have EXACTLY one '.txt' extension.\n");
        return;
    }

    FILE *fp = fopen(fname, "w");
    if (fp == NULL)
    {
        printf("ERROR: Unable to create backup file -> %s\n", fname);
        return;
    }

    int is_empty = 1;

    /* Traverse all hash indices */
    for (int i = 0; i < 27; i++)
    {
        main_node *mtemp = HT_arr[i].link;

        if (mtemp == NULL)
            continue;

        is_empty = 0;

        /* For each word */
        while (mtemp != NULL)
        {
            fprintf(fp, "#%d; %s; %d;", i, mtemp->word, mtemp->file_count);

            sub_node *stemp = mtemp->sublink;

            /* Write subnode info */
            while (stemp != NULL)
            {
                fprintf(fp, "%s; %d;", stemp->file_name, stemp->word_count);
                stemp = stemp->link;
            }

            fprintf(fp, " #\n");
            mtemp = mtemp->mainlink;
        }
    }

    fclose(fp);

    if (is_empty)
        printf("INFO: Database is empty. Backup file created with no data.\n");
    else
        printf("Backup saved successfully in file: %s\n", fname);
}
