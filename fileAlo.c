#include<stdio.h>
#include<string.h>
struct sfile
{
    int sb,l;
    int block[50];
    char name[40];
};
void linked()
{
    int n,sb,l,i,j,b[200],a,index=0;
    struct sfile f[200];
    char st[20];
    for(i=0;i<200;i++)
    b[i]=0;
    printf("no of files:");
    scanf("%d",&n);
    for(i=0;i<n;i++)
    {
        printf("file name:");
        scanf("%s",st);
        printf("enter starting block:");
        scanf("%d",&sb);
        if(b[sb]==0)
        {
            b[sb]=1;
            printf("no of block:");
            scanf("%d",&l);
            printf("enter blocks:");
            for(j=0;j<l;j++)
            {
                scanf("%d",&a);
                if(b[a]==0)
                {
                    b[a]=1;
                    f[index].block[j]=a;
                }
                else{
                    printf("already allocated block enter another:\n");
                    j--;
                }
            }
            strcpy(f[index].name,st);
            f[index].sb=sb;
            f[index].l=l;
            index++;
        }
        else{
            printf("already allocated block\n");
            continue;
        }
        
    }
    printf("fileno block length blocks\n");
    for(i=0;i<index;i++)
    {
        printf("%s\t%d\t%d\t",f[i].name,f[i].sb,f[i].l);
        for(j=0;j<f[i].l-1;j++)
        {
            printf("%d->",f[i].block[j]);
        }
        printf("%d\n",f[i].block[j]);
    }
}
void ind()
{
    int i,j,n,b[200],alloc[200][3],index=0,bl[200],fn;
    int sb,l,count;
    printf("no of files:");
    scanf("%d",&n);
    for(i=0;i<200;i++)
        b[i]=0;
    for(i=0;i<n;i++)
    {
        count=0;
        printf("file %d\nenter index block:",i+1);
        scanf("%d",&sb);
        if(b[sb]==0)
        {
            b[sb]=1;
            printf("no of blocks:");
            scanf("%d",&l);
        }
        else{
            printf("already allocated block\n");
            continue;
        }
        printf("enter blocks:");
        for(j=0;j<l;j++)
        {
            scanf("%d",&bl[j]);
            if(b[bl[j]]==0)
                count++;
        }
        if(count==l)
        {
            printf("file %d allocated\n",i+1);
            for(j=0;j<l;j++)
            {
                b[bl[j]]=1;
            }
            alloc[index][0]=i+1;
            alloc[index][1]=sb;
            alloc[index][2]=l;
            index++;
        }
        else{
            printf("file %d cannot be allocated in the blocks\n",i+1);
        }
    }
    printf("fileno\t\tindex\t\tlength\n");
    for(i=0;i<index;i++)
    {
        printf("%d\t\t%d\t\t%d\n",alloc[i][0],alloc[i][1],alloc[i][2]);
    }
    printf("enter fileno:");
    scanf("%d",&fn);
    for(i=0;i<index;i++)
    {
        if(alloc[i][0]==fn)
        {
        printf("file no:%d start block:%d length:%d \n",alloc[i][0],alloc[i][1],alloc[i][2]);
        fn=-1;
        }
    }
    if(fn!=-1)
        printf("not found\n");
}
void seq()
{
    int i,j,n,b[200],alloc[200][3],index=0,fn;
    int sb,l,count;
    printf("no of files:");
    scanf("%d",&n);
    for(i=0;i<200;i++)
        b[i]=0;
    for(i=0;i<n;i++)
    {
        printf("file %d\nstarting block:",i+1);
        scanf("%d",&sb);
        printf("length:");
        scanf("%d",&l);
        count=0;
        for(j=sb;j<(l+sb);j++)
        {
            if(b[j]==0)
                count++;
        }
        if(count==l)
        {
            printf("file %d allocated\n",i+1);
            for(j=sb;j<(l+sb);j++)
            {
                if(b[j]==0)
                    b[j]=1;
            }
            alloc[index][0]=i+1;
            alloc[index][1]=sb;
            alloc[index][2]=l;
            index++;
        }
        else{
            printf("file %d cannot be allocated\n",i+1);
        }
    }
    printf("fileno\t\tstarting block\t\tlength\n");
    for(i=0;i<index;i++)
    {
        printf("%d\t\t%d\t\t%d\n",alloc[i][0],alloc[i][1],alloc[i][2]);
    }
    printf("enter fileno:");
    scanf("%d",&fn);
    for(i=0;i<index;i++)
    {
        if(alloc[i][0]==fn)
        {
        printf("file no:%d start block:%d length:%d \n",alloc[i][0],alloc[i][1],alloc[i][2]);
        fn=-1;
        }
    }
    if(fn!=-1)
        printf("not found\n");
}
void main()
{
    int c;
    while(1)
    {
        printf("1-seq,2-ind,3-linked\nchoice:");
        scanf("%d",&c);
        switch(c)
        {
            case 1:seq();
            break;
            case 2:ind();
            break;
            case 3:linked();
            break;
            default:printf("wrong choice...");
        }
        if(c>3)
        break;
    }
}