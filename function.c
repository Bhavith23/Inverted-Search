#include "header.h"


/* Validate that there are more than one argument (argc > 1) */
int validate_args(int argc)
{
    if (argc > 1)
        return SUCCESS;
    else
        return FAILURE;
}

/* Validate that the file has .txt extension */
int validate_extn(const char *fname)
{
    if (fname == NULL)
        return FAILURE;

    const char *dot = strrchr(fname, '.');
    
    if (dot && strcmp(dot, ".txt") == 0)
        return SUCCESS;
    else
        return FAILURE;
}

/* Validate that file exists and is not empty */
int validate_file_not_empty(const char *fname)
{
    if (fname == NULL)
        return FAILURE;

    FILE *fp = fopen(fname, "r");
    if (fp == NULL)
        return FAILURE;

    int ch = fgetc(fp);
    fclose(fp);

    if (ch == EOF)
        return FAILURE;
    else
        return SUCCESS;
}

/* Check whether a file name is already present in the file list
   Returns 1 if not duplicate, 0 if duplicate */
int check_duplicate(Flist *head, const char *filename)
{
    while (head)
    {
        if (strcmp(head->file_name, filename) == 0)
            return FAILURE;  /* duplicate found */
        head = head->next;
    }
    return SUCCESS;  /* not duplicate */
}

/* Insert filename into file list (at end)
   Returns updated head pointer */
Flist *insert_filelist_last(Flist *head, const char *filename)
{
    Flist *new = (Flist *)malloc(sizeof(Flist));
    if (new == NULL)
        return head;

    strcpy(new->file_name, filename);
    new->next = NULL;

    if (head == NULL)
        return new;

    Flist *temp = head;
    while (temp->next)
        temp = temp->next;

    temp->next = new;
    return head;
}
