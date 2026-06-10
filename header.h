#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 1
#define FAILURE 0

/* ---------- STRUCT DEFINITIONS ---------- */

/* File list node */
typedef struct Flist
{
    char file_name[50];
    struct Flist *next;
} Flist;

/* Sub-node: represents file occurrence of a word */
typedef struct sub_node
{
    char *file_name;
    int word_count;
    struct sub_node *link;
} sub_node;

/* Main-node: represents a word */
typedef struct main_node
{
    char *word;
    int file_count;
    struct sub_node *sublink;
    struct main_node *mainlink;
} main_node;

/* Hash table cell */
typedef struct hash_t
{
    int index;
    struct main_node *link;
} hash_t;

/* ---------- FUNCTION DECLARATIONS ---------- */

/* validation functions */
int validate_args(int argc);
int validate_extn(const char *fname);
int validate_file_not_empty(const char *fname);

/* file list functions */
int   check_duplicate(Flist *head, const char *filename);
Flist *insert_filelist_last(Flist *head, const char *filename);

/* database creation / display / save / update / search */
int  Create_database(hash_t *HT_arr, Flist *Flist_head);
void display_database(hash_t *arr, int size);
void Save_DB(char *fname, hash_t *HT_arr);
int  Update_database(hash_t *HT_arr, int *db_status);
void search_database(hash_t *arr, int size);

#endif
