#include "main.h"

void create_database(hash_t *arr)
{
    for(int i=0;i<27;i++)
    {
        arr[i].index=i;
        arr[i].link=NULL;
    }
}

int get_indx(char *word)
{
    if(word[0]>='a' && word[0]<='z')
        return word[0] -'a';
    else if(word[0]>='A' && word[0]<='Z')
        return word[0]-'A';
    else
        return FAILURE;
}

char insert_word(hash_t *arr,Flist **head,int indx,char *word,char *filename)
{
    M_node *mtemp=arr[indx].link;
    M_node *mprev=NULL;
    if(arr[indx].link==NULL)
    {
        /*create main node*/

        M_node *m_new=malloc(sizeof(M_node));
        S_node *s_new=malloc(sizeof(S_node));
        if(m_new==NULL || s_new==NULL)
        {
            printf("Memory allocation Failed\n");
            return FAILURE;
        }
        strcpy(m_new->word,word);
        m_new->filecount=1;
        m_new->sublink=s_new;
        m_new->mainlink=NULL;
        
        /*create sub node*/
 
        strcpy(s_new->fname,filename);
        s_new->wordcount=1;
        s_new->slink=NULL;

        arr[indx].link=m_new;
        //printf("Created Database Successfully\n");
        return SUCCESS;
    }
    else
    {
        while(mtemp)
        {
            S_node *stemp=mtemp->sublink;
            S_node *sprev=NULL;
            if(strcmp(mtemp->word,word)==0)
            {
                while(stemp)
                {
                    if(strcmp(stemp->fname,filename)==0)
                    {
                        stemp->wordcount++;
                        return SUCCESS;
                    }
                    sprev=stemp;
                    stemp=stemp->slink;
                }
                //if the file is not exist we have to create another sub node
                S_node *s_new=malloc(sizeof(S_node));
                strcpy(s_new->fname,filename);
                s_new->wordcount=1;
                s_new->slink=NULL;

                sprev->slink=s_new;              
                mtemp->filecount++;
                return SUCCESS;

            }
            mprev=mtemp;
            mtemp=mtemp->mainlink;
        }
    }
    S_node *s_new=malloc(sizeof(S_node));
    M_node *m_new=malloc(sizeof(M_node));

    strcpy(m_new->word,word);
    m_new->filecount=1;
    m_new->sublink=s_new;
    m_new->mainlink=NULL;

    strcpy(s_new->fname,filename);
    s_new->wordcount=1;
    s_new->slink=NULL;

    mprev->mainlink=m_new;
    //printf("Created Database Successfully\n");
    return SUCCESS;
}
