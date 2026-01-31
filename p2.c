#include<stdio.h>

int bnum,pnum,blocks[100],process[100];

void firstFit(){
    int bcopy[100],flag;
    for(int i=0; i<bnum; i++){
        bcopy[i]=blocks[i];
    }
    for(int i=0; i<pnum; i++){
        flag=0;
        for(int j=0; j<bnum; j++){
            if(process[i]<=bcopy[j]){
                printf("Process P%d allocated to block %d\n",i+1,j+1);
                bcopy[j] = bcopy[j]-process[i];
                flag=1;
                break;
            }
        }
        if(flag == 0){
            printf("Process P%d cannot be allocated\n",i+1);
        }
    }
}

void bestFit(){
    int bcopy[100],flag,best,ind;
    for(int i=0; i<bnum; i++){
        bcopy[i]=blocks[i];
    }
    for(int i=0; i<pnum; i++){
        best=bcopy[0];
        for(int j=0; j<bnum; j++){
            if(bcopy[j]-process[i] < best && bcopy[j]-process[i] > 0){
                best = bcopy[j];
                ind=j;
            }
        }
        if(best >= process[i]){
            printf("Process P%d is allocated to block %d\n",i+1,ind + 1);
            bcopy[ind]=bcopy[ind]-process[i];
        } else {
             printf("Process P%d cannot be allocated\n",i+1);
        }
    }
}

void worstFit(){
    int bcopy[100],flag,worst,ind;
    for(int i=0; i<bnum; i++){
        bcopy[i]=blocks[i];
    } 
    for(int i=0; i<pnum; i++){
        worst=bcopy[0];
        for(int j=0; j<bnum; j++){
            if(bcopy[j]>worst){
                worst = bcopy[j];
                ind = j;
            }
        }
        if(worst >= process[i]){
            printf("Process P%d allocated to block %d\n",i+1,ind+1);
            bcopy[ind]=bcopy[ind]-process[i];
        } else {
             printf("Process P%d cannot be allocated\n",i+1);
        }
    }
}

int main(){
    printf("Enter the number of blocks : ");
    scanf("%d",&bnum);
    printf("Enter the size of each block : \n");
    for(int i=0; i<bnum; i++){
        scanf("%d",&blocks[i]);
    }

    printf("Enteer the number of processes : ");
    scanf("%d",&pnum);
    printf("Enter the size of each process : \n");
    for(int i=0; i<pnum; i++){
        scanf("%d",&process[i]);
    }
    int choice;
    do{
        printf("Menu\n1.First fit\n2.Best fit\n3.Worst fit\n4.Exit\nEnter your choice : ");
        scanf("%d",&choice);

        switch(choice){
            case 1 : firstFit();
                     break;
            case 2 : bestFit();
                     break;
            case 3 : worstFit();
                     break;
            case 4 : printf("Exiting...\n");
                     break;
            default : printf("Invalid Entry.Please try again\n");
        }
    }while(choice != 4);
    return 0;
}