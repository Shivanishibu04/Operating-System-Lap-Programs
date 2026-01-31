#include<stdio.h>

int isPageFound(int frame[], int n, int page){
    for(int i=0;i<n; i++){
        if(frame[i] == page){
            return 1;
        }
    }
    return 0;
}

void fifo(int fno,int pno,int frame[],int page[]){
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
int main(){
  int fno,pno,frame[100],page[100];
  printf("Enter the number of frames : ");
  scanf("%d",&fno);
  printf("Enter the number of page requests : ");
  scanf("%d",&pno);
  printf("Enter the page string : ");
  for(int i=0; i<pno; i++){
    scanf("%d",&page[i]);
  }
  fifo(fno,pno,frame,page);
  return 0;
}