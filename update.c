#include "header.h"

int Update_database(hash_t *HT_arr, int *db_status)
{
    char fname[50];

    /*cannot update after Create_database */
    if (db_status && *db_status == 1)
    {
        printf("ERROR: Cannot update database after it was created using Create Database.\n");
        return FAILURE;
    }

    /* cannot update more than once */
    if (db_status && *db_status == 2)
    {
        printf("ERROR: Database already updated once. Cannot update again.\n");
        return FAILURE;
    }

    printf("Enter the backup file name: ");
    if (scanf("%49s", fname) != 1)
    {
        printf("Error: Invalid input.\n");
        return FAILURE;
    }

    /* validate extension and non-empty file */
    if (!validate_extn(fname))
    {
        printf("Error: %s -> invalid file extension (only .txt allowed)\n", fname);
        return FAILURE;
    }

    if (!validate_file_not_empty(fname))
    {
        printf("Error: %s -> file empty or not accessible\n", fname);
        return FAILURE;
    }

    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
    {
        printf("Error: Unable to open file %s\n", fname);
        return FAILURE;
    }

    /* Read backup entries and merge into existing hash table
    */
    int   index, file_count;
    char  word[50];
    int   ch;

    while (fscanf(fp, " #%d; %49[^;]; %d;", &index, word, &file_count) == 3)
    {
        if (index < 0 || index > 26)
        {
            printf("Warning: invalid index %d in backup. Skipping.\n", index);
            while ((ch = fgetc(fp)) != '\n' && ch != EOF);
            continue;
        }

        /* find existing main_node or create new */
        main_node *mtemp = HT_arr[index].link;
        main_node *prev  = NULL;
        int       found  = 0;

        while (mtemp)
        {
            if (strcmp(mtemp->word, word) == 0)
            {
                found = 1;
                break;
            }
            prev  = mtemp;
            mtemp = mtemp->mainlink;
        }

        main_node *word_node = NULL;

        if (!found)
        {
            word_node = malloc(sizeof(main_node));
            if (!word_node)
            {
                printf("Malloc failed for main node\n");
                fclose(fp);
                return FAILURE;
            }

            word_node->word = malloc(strlen(word) + 1);
            if (!word_node->word)
            {
                free(word_node);
                printf("Malloc failed for word\n");
                fclose(fp);
                return FAILURE;
            }

            strcpy(word_node->word, word);
            word_node->file_count = 0;
            word_node->sublink    = NULL;
            word_node->mainlink   = NULL;

            if (HT_arr[index].link == NULL)
                HT_arr[index].link = word_node;
            else
                prev->mainlink = word_node;
        }
        else
        {
            word_node = mtemp;
        }

        /* read subnodes and merge: add counts if file exists, else append new subnode */
        for (int i = 0; i < file_count; i++)
        {
            char bfile[50];
            int  wcount;

            if (fscanf(fp, " %49[^;]; %d;", bfile, &wcount) != 2)
            {
                printf("Error: Corrupted backup format while reading file entries.\n");
                fclose(fp);
                return FAILURE;
            }

            sub_node *stemp = word_node->sublink;
            sub_node *prev_s  = NULL;
            int file_found = 0;

            while (stemp)
            {
                if (strcmp(stemp->file_name, bfile) == 0)
                {
                    /* merge: add counts */
                    stemp->word_count += wcount;
                    file_found = 1;
                    break;
                }
                prev_s = stemp;
                stemp  = stemp->link;
            }

            if (!file_found)
            {
                sub_node *new_sub = malloc(sizeof(sub_node));
                if (!new_sub)
                {
                    printf("Malloc failed for sub node\n");
                    fclose(fp);
                    return FAILURE;
                }

                new_sub->file_name = malloc(strlen(bfile) + 1);
                if (!new_sub->file_name)
                {
                    free(new_sub);
                    printf("Malloc failed for file_name\n");
                    fclose(fp);
                    return FAILURE;
                }

                strcpy(new_sub->file_name, bfile);
                new_sub->word_count = wcount;
                new_sub->link       = NULL;

                if (word_node->sublink == NULL)
                    word_node->sublink = new_sub;
                else
                    prev_s->link = new_sub;

                word_node->file_count++;
            }
        }

        /* consume trailing '#' */
        fscanf(fp, " #");
    }

    fclose(fp);

    /* mark DB updated from backup */
    if (db_status)
        *db_status = 2;

    printf("✅ Database updated successfully from backup file: %s\n", fname);
    return SUCCESS;
}
