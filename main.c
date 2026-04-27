/*
    Name        : Inverted Search Project
    Date        : 30/1/2026
    Author      : Sanjay S
    Description : Inverted search is a technique used to store words from multiple files in a hash-table based database 
                so that a word can be searched quickly.
                For each word, the system maintains the list of files in which it appears along with its occurrence count,
                enabling fast and efficient searching without scanning all files again.
*/

#include "main.h"
 
int main(int argc,char *argv[])
{
    Flist *head=NULL;
    char word[20];
    validation(argc,argv,&head);
    hash_t arr[27];
    create_database(arr);
    while(1)
    {
        
        printf("⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯ Menu ⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯⋯\n");
        printf("1.Create database\n");
        printf("2.Display Database\n");
        printf("3.Search Database\n");
        printf("4.Save\n");
        printf("5.Update Database\n");
        printf("6.Exit\n");

        int op;
        printf("Enter the option : ");
        scanf("%d",&op);
        switch(op)
        {
            case 1:
            for(int i=1;i<argc;i++)
            {
                FILE *fp=fopen(argv[i],"r");
                if(fp==NULL)
                {
                    printf("File %s not found\n",argv[i]);
                    continue;
                }
                while(fscanf(fp,"%s",word)!=EOF)
                {
                    int indx=get_indx(word);
                    if(indx>=0 && indx<26)
                        insert_word(arr,&head,indx,word,argv[i]);
                }
                fclose(fp);
            }
            printf("Created Database Successfully\n");
            break;

            case 2:
            display_database(arr);
            break;

            case 3:
            char searchword[20];
            printf("Enter the word to be searched :");
            scanf("%s",searchword);
            int indx=get_indx(searchword);
            if(indx<0 || indx>=26)
            {
                printf("Invalid Index for Word ");
                return FAILURE;
            }
            search_database(arr,searchword,indx);
            break;

            case 4:
            char savefile[20];
            printf("Enter the file name to be save : ");
            scanf("%s",savefile);
            save_database(arr,savefile);
            break;

            case 5:
            char updte_fname[20];
            printf("Enter the file name to be update:");
            scanf("%s",updte_fname);
            
            Update_database(arr,&head,updte_fname);
            display_database(arr);
            break;

            case 6:
			return SUCCESS;

			default: 
            printf("Enter proper choice !!\n");
			break;
        }
    }
}

int validation(int argc,char *argv[],Flist **head)
{
    for(int i=1;i<argc;i++)
    {
        if(strstr(argv[i],".txt")==NULL)
        {
            printf("Text file is not present\n");
            continue;
        }   
        else 
        {
            //printf("Text file is present\n");
        }
    
        FILE *fp=fopen(argv[i],"r");
        if(fp==NULL)
        {
            printf("File is not present\n");
            continue;
        }
        fseek(fp,0,SEEK_END);
        if(ftell(fp)==0)
        {
            printf("File is Empty\n");
            continue;
        }
        // else
        //     printf("File is not Empty\n");
        
        if(insert_at_last(head,argv[i])==0)
        {
            //printf("Duplicate\n");
            continue;
        }
        else
            printf("Not Duplicate\n");
        printf("File is added to list\n");
    }
}

int insert_at_last(Flist **head,char *filename)
{
    Flist *new=malloc(sizeof(Flist));
    if(new==NULL)
    {
        return FAILURE;
    }
    else
    {
        strcpy(new->filename,filename);
        new->link=NULL;
    }
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    else
    {
        Flist *temp=*head;
        while(temp->link!=NULL)
        {
            temp=temp->link;
        }
        temp->link=new;
    }
    return SUCCESS;
}