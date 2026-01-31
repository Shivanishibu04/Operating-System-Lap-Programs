#include<stdio.h>

int isPageFound(int frame[], int n, int page){
    for(int i=0;i<n; i++){
        if(frame[i] == page){
            return 1;
        }
    }
    return 0;
}

int optimalFrame(int i, int p[], int f,int pno){
    int count = 0;
    for(int j=i; j<pno; j++){
        count++;
        if(p[j]==f){
            return count;
        }
    }
}
void optimal(int fno,int pno,int frame[],int page[]){
    int i,j,k,count=0,pf=0,index,max,x;
    int optArr[fno][pno];
    for(i=0;i<pno;i++){
        if(isPageFound(frame,fno,page[i])){
        } else {
            pf++;
            if(count == fno){
                int max = -1;
                for(j=0;j<fno;j++){
                    x=optimalFrame(i,page,frame[j],pno);
                    if(x>max){
                        max=x;
                        index=j;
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
                optArr[k][i]=frame[j];
                k++;
            } else {
                optArr[k][i]=-1;
                k++;
            }
        }
    }
    printf("Pages :\n");
     for(i=0;i<pno;i++){
        printf("%d  ",page[i]);
    }
    printf("\n");
    printf("Page Frame : \n");
    for(i=0; i<fno;i++){
        for(j=0; j<pno; j++){
            if(optArr[i][j]!=-1){
                printf("%d\t",optArr[i][j]);
            } else {
                printf(" \t");
            }
        }
        printf("\n");
    }
    printf("Number of page faults : %d",pf);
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
  optimal(fno,pno,frame,page);
  return 0;
}