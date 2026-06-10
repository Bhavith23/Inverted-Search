/*******************************************
* Name        :  Bhavith M Gowda
* Title       : Inverted Search
* Date        :  12-11-2025
* Description :  An inverted search system that indexes words from multiple files using a hash table and linked lists.
                 It quickly retrieves the files in which a searched word appears.
*********************************************/

#include "header.h"

int main(int argc, char *argv[])
{
    if (validate_args(argc) == FAILURE)
    {
        printf("Error: Please provide at least one file name.\n");
        return 0;
    }

    Flist *head = NULL;

    for (int i = 1; i < argc; i++)
    {
        int valid = 1;

        if (validate_extn(argv[i]) == FAILURE)
        {
            printf("Error: %s -> invalid file extension (only .txt allowed)\n", argv[i]);
            valid = 0;
        }

        if (valid && validate_file_not_empty(argv[i]) == FAILURE)
        {
            printf("Error: %s -> file empty or not accessible\n", argv[i]);
            valid = 0;
        }

        if (valid && check_duplicate(head, argv[i]) == FAILURE)
        {
            printf("Warning: duplicate file ignored -> %s\n", argv[i]);
            valid = 0;
        }

        if (valid)
            head = insert_filelist_last(head, argv[i]);
    }

    if (head == NULL)
    {
        printf("No valid files to process.\n");
        return 0;
    }

    printf("\nFiles to be processed:\n");
    {
        int i = 1;
        Flist *t = head;
        while (t)
        {
            printf("%d. %s\n", i++, t->file_name);
            t = t->next;
        }
    }

    hash_t HT_arr[27];
    for (int i = 0; i < 27; i++)
    {
        HT_arr[i].index = i;
        HT_arr[i].link  = NULL;
    }

    /* db_status:
       0 = no DB yet
       1 = created using Create_database
       2 = updated from backup (Update_database)
    */
    int db_status = 0;
    int choice;

    while (1)
    {
        printf("\n1.Create Database\n2.Display Database\n3.Search Database\n4.Save Database\n5.Update Database\n6.Exit\n");
        printf("Enter the choice: ");

        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                /* After Create_database once, cannot create again */
                if (db_status == 1)
                {
                    printf("ERROR: Database already created using Create Database. Cannot create again.\n");
                    break;
                }

                if (Create_database(HT_arr, head))
                {
                    printf("Database created successfully.\n");
                    db_status = 1;
                }
                else
                {
                    printf("Database creation failed.\n");
                }
                break;

            case 2:
                display_database(HT_arr, 27);
                break;

            case 3:
                search_database(HT_arr, 27);
                break;

            case 4:
            {
                char fname[20];
                printf("Enter the backup file name\n");
                scanf("%19s", fname);
                Save_DB(fname, HT_arr);
                break;
            }

            case 5:
                if (Update_database(HT_arr, &db_status))
                {
                    printf("Update from backup completed.\n");
                    display_database(HT_arr, 27);
                }
                else
                {
                    printf("Update from backup failed or was denied.\n");
                }
                break;

            case 6:
                printf("Exited Successfully✅\n");
                return 0;

            default:
                printf("Invalid choice\n");
                break;
        }
    }

    return 0;
}
