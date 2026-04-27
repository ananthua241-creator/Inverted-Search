#ifndef MAIN_H
#define MAIN_L

#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
	char filename[20];
	struct node *link;
}Flist;

typedef struct s_node
{
    int wordcount;
    char fname[50];
    struct s_node *slink;
}S_node;

typedef struct m_node
{
    char word[100];
    int filecount;
    struct s_node *sublink;
    struct m_node *mainlink;
}M_node;

typedef struct hash
{
    int index;
    M_node *link;
}hash_t;

int validation(int argc,char *argv[],Flist **head);
int insert_at_last(Flist **head,char *filename);
void create_database(hash_t *arr);
int get_indx(char *word);
char insert_word(hash_t *arr,Flist **head,int indx,char *word,char *filename);
int display_database(hash_t *arr);
int search_database(hash_t *arr,char *searchword,int indx);
int save_database(hash_t *arr,char *savefile);
int Update_database(hash_t *arr,Flist **head,char *updte_fname);
int Upload_to_database(int indx,char *word,hash_t *arr,char *filename);

#endif