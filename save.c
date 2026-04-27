#include"main.h"

int save_database(hash_t *arr,char *savefile)
{
    FILE *fp=fopen(savefile,"w");
    if(fp==NULL)
        return FAILURE;
    for(int i = 0; i < 26; i++)
    {
        M_node *mtemp=arr[i].link;
        while(mtemp)
        {
            fprintf(fp,"Index : %d | Word : %s | File Count : %d | ",i,mtemp->word,mtemp->filecount);
            S_node *stemp=mtemp->sublink;
            while(stemp)
            {
                fprintf(fp,"File Name : %s | Word Count : %d \n",stemp->fname,stemp->wordcount);
                stemp=stemp->slink;
            }
            fprintf(fp,"\n");
            mtemp=mtemp->mainlink;
        }
    }
    fclose(fp);
    printf("Database saved Successfully in %s \n",savefile);
    return SUCCESS;
}