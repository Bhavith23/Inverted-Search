#include "header.h"

int Create_database(hash_t *HT_arr, Flist *Flist_head)
{
  Flist *temp_1 = Flist_head;
  while(temp_1 != NULL)
  {
    FILE *fptr = fopen(temp_1->file_name, "r");
    if (!fptr) 
    { 
        temp_1 = temp_1->next;
        continue; 
    }

    char word[50];
    while(fscanf(fptr, "%49s", word) == 1)
    {
      int index;
      if(word[0] >= 'a'  && word[0] <= 'z' )
      {
        index = word[0] - 'a';
      }
      else if(word[0] >= 'A'  && word[0] <= 'Z')
      {
        index = word[0] - 'A';
      }
      else
      {
        index = 26;
      }

      /* create / search */
      main_node *main_temp = HT_arr[index].link;
      main_node *prev = NULL;
      int found_word = 0;

      /* 🔍 Search for existing word */
      while (main_temp)
      {
        if (strcmp(main_temp->word, word) == 0)
        {
          found_word = 1;
          break;
        }
        prev = main_temp;
        main_temp = main_temp->mainlink;
      }

      /* 🆕 If new word → create main node + sub node */
      if (!found_word)
      {
        main_node *new_main = malloc(sizeof(main_node));
        if (new_main == NULL)
        {
          printf("Malloc failed for main node\n");
          fclose(fptr);
          return FAILURE;
        }

        new_main->word = malloc(strlen(word) + 1);
        if (!new_main->word) 
        { 
            free(new_main); 
            fclose(fptr); 
            return FAILURE; 
        }
        strcpy(new_main->word, word);
        new_main->file_count = 1;
        new_main->mainlink = NULL;
        new_main->sublink = NULL;

        sub_node *new_sub = malloc(sizeof(sub_node));
        if (new_sub == NULL)
        {
          printf("Malloc failed for sub node\n");
          free(new_main->word);
          free(new_main);
          fclose(fptr);
          return FAILURE;
        }
        new_sub->word_count = 1;
        new_sub->file_name = malloc(strlen(temp_1->file_name) + 1);
        if (!new_sub->file_name)
         { 
            free(new_sub); 
            free(new_main->word); 
            free(new_main); 
            fclose(fptr); 
            return FAILURE; 
        }
        strcpy(new_sub->file_name, temp_1->file_name);
        new_sub->link = NULL;
        new_main->sublink = new_sub;

        /* Insert into hash table */
        if (HT_arr[index].link == NULL)
          HT_arr[index].link = new_main;
        else
          prev->mainlink = new_main;
    }
      else
      {
        /* ✅ Word already exists — check for file repetition */
        sub_node *sub_temp = main_temp->sublink;
        sub_node *prev_sub = NULL;
        int found_file = 0;
        while (sub_temp)
        {
          if (strcmp(sub_temp->file_name, temp_1->file_name) == 0)
          {
            sub_temp->word_count++;
            found_file = 1;
            break;
          }
          prev_sub = sub_temp;
          sub_temp = sub_temp->link;
        }
        /* If file name not found — add new subnode */
        if (!found_file)
        {
          sub_node *new_sub = malloc(sizeof(sub_node));
          if (new_sub == NULL)
          {                
            printf("Malloc failed for sub node\n");
            fclose(fptr);
            return FAILURE;
          }
          new_sub->word_count = 1;
          new_sub->file_name = malloc(strlen(temp_1->file_name) + 1);
          if (!new_sub->file_name) 
          {
             free(new_sub);
              fclose(fptr); 
              return FAILURE; 
           }
          strcpy(new_sub->file_name, temp_1->file_name);
          new_sub->link = NULL;

          if (prev_sub)
            prev_sub->link = new_sub;
          else
            main_temp->sublink = new_sub;

          main_temp->file_count++;
        }
      }
    } /* end word loop */

    fclose(fptr);
    temp_1 = temp_1->next;    
  } /* end files loop */

  printf("\n✅ Database created successfully\n");
  return SUCCESS;
}
