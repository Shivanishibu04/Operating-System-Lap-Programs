#include<stdio.h>

struct Frame{
    int content,count,freq,index;
}frm[10];

void clearFrames(int frame[], int size) {
    for (int i = 0; i < size; i++) {
        frame[i] = -1;  // Assuming -1 indicates an empty frame
    }
}
int isPageFound(int frame[], int n, int page){
    for(int i=0;i<n; i++){
        if(frame[i] == page){
            return 1;
        }
    }
    return 0;
}

void fifo(int fno,int pno,int frame[],int page[]){
    clearFrames(frame, fno);
    int i,j,k,pf=0,count=0,front=0;
    int fifoArr[fno][pno];
    for(i=0;i<pno; i++){
        if(isPageFound(frame,fno,page[i])){
        } else {
            pf++;
            frame[front]=page[i];
            front=(front+1)%fno;
            if(count != fno){
                count++;
            }
        }
        for(j=0,k=0;j<fno;j++){
            if(k<count){
                fifoArr[k][i]=frame[j];
                k++;
            } else {
                fifoArr[k][i]=-1;
                k++;
            }
        }
    }
    printf("Pages\n");
    for(i=0;i<pno;i++){
        printf("%d  ",page[i]);
    }
    printf("\n");
    for(i=0;i<fno;i++){
        for(j=0;j<pno;j++){
            if(fifoArr[i][j] != -1){
                printf("%d\t",fifoArr[i][j]);
            } else {
                printf(" \t");
            }
        }
        printf("\n");
    }
    printf("No. of page faults : %d",pf);
}
int recentAccess(int i, int p[], int f){
    int count = 0;
    for(int j=i; j>=0; j--){
        count++;
        if(p[j]==f){
            return count;
        }
    }
}
void lru(int fno,int pno,int frame[],int page[]){
    clearFrames(frame, fno);
    int i,j,k=0,x,count=0,pf=0,index,max;
    int lruArr[fno][pno];
    for(i=0;i<pno;i++){
        if(isPageFound(frame,fno,page[i])){
       ; } else {
            pf++;
            if(count == fno){
                int max = -1;
                for(j=0;j<fno;j++){
                    x=recentAccess(i,page,frame[j]);
                    if(x>max){
                        max = x;
                        index = j;
                    }
                }
                frame[index]=page[i];
            } else {
                frame[count]=page[i];
                count++;
            }
        }
        for(j=0,k=0;j<fno;j++){
            if(k<count){
                lruArr[k][i] = frame[j];
                k++;
            } else {
                lruArr[k][i] = -1;
                k++;
            }
        }
    }
    printf("Pages\n");
    for(i=0;i<pno;i++){
        printf("%d  ",page[i]);
    }
    printf("\n");
    for(i=0;i<fno;i++){
        for(j=0;j<pno;j++){
            if(lruArr[i][j] != -1){
                printf("%d\t",lruArr[i][j]);
            } else {
                printf(" \t");
            }
        }
        printf("\n");
    }
    printf("No. of page faults : %d",pf);
}

void lfu(int fno,int pno,int page[]){
    int i,j,k,pf,id,cnt,min,max;
    pf=0;
    id=0;
    cnt=1;
    for(i=0;i<fno;i++){
        frm[i].content=-1;
        frm[i].count=0;
        frm[i].freq=0;
    }
    printf("\nPage\tStatus\tFrame\n");
    for(i=0;i<pno;i++){
        printf("%d\t",page[i]);
        for(j=0;j<fno;j++){
            if(frm[j].content==page[i]){
                printf("HIT\t");
                frm[j].freq++;
                break;
            }
        }
        if(j==fno){
            pf++;
            printf("MISS\t");
            if(id<fno){
                frm[id].content=page[i];
                frm[id].count=cnt++;
                frm[id].freq++;
                id++;
            }
            else{
                min=0;
                for(j=0;j<fno;j++){
                    if(frm[j].freq<frm[min].freq){
                        min=j;
                    }
                    else if(frm[j].freq==frm[min].freq && frm[j].count<frm[min].count)
                        min=j;
                }
                frm[min].content=page[i];
                frm[min].count=cnt++;
                frm[min].freq=1;
            }
        }
        for(j=0;j<fno;j++){
            if(frm[j].content!=-1){
                printf("%d ",frm[j].content);
            }
        }
        printf("\n");
    }
    printf("\nNo. of page faults: %d\n",pf);
}
int main(){
  int choice,fno,pno,frame[100],page[100];
  printf("Enter the number of frames : ");
  scanf("%d",&fno);
  printf("Enter the number of page requests : ");
  scanf("%d",&pno);
  printf("Enter the page string : ");
  for(int i=0; i<pno; i++){
    scanf("%d",&page[i]);
  }
  do{
    printf("\nMENU\n1.fifo\n2.LRU\n3.LFU\n4.Exit\nEnter your choice : ");
    scanf("%d",&choice);
    switch(choice){
        case 1 : fifo(fno,pno,frame,page);
                 break;
        case 2 : lru(fno,pno,frame,page);
                 break;
        case 3 : lfu(fno,pno,page);
                 break;
        case 4 : printf("Exiting...\n");
                 break;
        default :printf("Invalid choice.Please try again.\n");
    }
  } while(choice != 4);
  return 0;
}
