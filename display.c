#include"main.h"

int display_database(hash_t *arr)
{
    for(int i = 0; i < 26; i++)
    {
        M_node *mtemp=arr[i].link;
        if(mtemp==NULL)
            continue;
        while(mtemp)
        {
            printf("Index : %-5d | Word : %-10s | File Count : %-5d | ",i,mtemp->word,mtemp->filecount);
            S_node *stemp=mtemp->sublink;
            while(stemp)
            {
                printf(" File Name : %-10s | Word Count : %-5d \n",stemp->fname,stemp->wordcount);
                stemp=stemp->slink;
            }
            printf("\n");
            mtemp=mtemp->mainlink;
        }
    }
}