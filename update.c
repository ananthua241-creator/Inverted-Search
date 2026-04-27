#include"main.h"

int Update_database(hash_t *arr,Flist **head,char *updte_fname)
{
    char *ext = strrchr(updte_fname, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("File is not .txt format\n");
        return FAILURE;
    }
    FILE *fp=fopen(updte_fname,"r");
    if(fp==NULL)
    {
        printf("Unable to open file\n");
        return FAILURE;
    }
    fseek(fp,0,SEEK_END);
    if(ftell(fp)==0)
    {
        printf("File is empty\n");
        fclose(fp);
        return FAILURE;
    }
    fseek(fp,0,SEEK_SET);
    Flist *new=malloc(sizeof(Flist));
    if(new==NULL)
        return FAILURE;
    else
    {
        strcpy(new->filename,updte_fname);
        new->link=NULL;
    }
    if(*head==NULL)
    {
        *head=new;
    }
    else
    {
        Flist *temp=*head;
        while(temp)
        {
            if(strcmp(temp->filename,updte_fname)==0)
            {
                printf("Duplicate file found\n");
                free(new);
                fclose(fp);
                return FAILURE;
            }
            if (temp->link == NULL)
                break;
            temp = temp->link;
        }
        temp->link=new;
    }
    char word[50];
    while (fscanf(fp, "%s", word) != EOF)
    {
        int i = 0;
        // convert to lowercase
        while (word[i])
        {
            word[i] = tolower(word[i]);
            i++;
        }
        int indx=get_indx(word);
        Upload_to_database(indx,word,arr,updte_fname);
    }
    fclose(fp);
    printf("Database updated successfully from %s\n", updte_fname);
    return SUCCESS;
}

int Upload_to_database(int indx,char *word,hash_t *arr,char *filename)
{
    M_node *mtemp=arr[indx].link;
    M_node *mprev=NULL;
    while(mtemp)
    {
        S_node *stemp=mtemp->sublink;
        S_node *sprev=NULL;
        if(strcmp(mtemp->word,word)==0)
        {
            //traverse sub nodes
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
            //if the file is not exist we have to create another subnode
            S_node *s_new=malloc(sizeof(S_node));
            strcpy(s_new->fname,filename);
            s_new->wordcount=1;
            s_new->slink=NULL;

            sprev->slink=s_new;
            mtemp->filecount++;
            return SUCCESS;
        }
        mprev = mtemp;
        mtemp = mtemp->mainlink;
    }
    S_node *s_new = malloc(sizeof(S_node));
    M_node *m_new = malloc(sizeof(M_node));


    strcpy(m_new->word, word);
    m_new->filecount = 1;
    m_new->sublink = s_new;
    m_new->mainlink = arr[indx].link;
    arr[indx].link = m_new;

    strcpy(s_new->fname, filename);
    s_new->wordcount = 1;
    s_new->slink = NULL;
    return SUCCESS;
}