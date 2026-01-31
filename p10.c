#include<stdio.h>
#include<stdlib.h>

int req[100];
int head,n,size,pp,tag;

void cscan(){
    int i,j,k,headmov =0,temp,ind;
   for(i=0;i<n-1;i++){
       for(j=0;j<n-1-i; j++){
         if(req[j]>req[j+1]){
            temp=req[j];
            req[j] = req[j+1];
            req[j+1] = temp;
         }
       }
   }
   for(i=0;i<n;i++){
    if(head<req[i]){
        ind=i;
        break;
    }
   }
   printf("Order : %d ",head);
   if(tag == 1){
    for(i=ind; i<n;i++){
        headmov = headmov + abs(req[i]-head);
        head = req[i];
        printf("%d ",head);
    }
    headmov = headmov + abs(size-1-head);
    head = 0;
    headmov += size - 1;
    for(i=0;i<ind;i++){
        headmov = headmov + abs(head-req[i]);
        head = req[i];
        printf("%d ",head);
    }
   } else {
    for(i=ind-1;i>=0; i--){
        headmov = headmov + abs(head - req[i]);
        head = req[i];
        printf("%d ",head);
    }
    headmov = headmov + abs(head-0);
    head= size-1;
    headmov += size - 1;
    for(i=n-1; i<=ind;i--){
        headmov = headmov + abs(head-req[i]);
        head = req[i];
        printf("%d ",head);
    }
   }
   printf ("seek time = %d",headmov);
}
int main(){
    int i, j;
    printf("Enter the number of requests : ");
    scanf("%d",&n);
    printf("Enter the requests : ");
    for(i=0;i<n;i++){
        scanf("%d",&req[i]);
    } 
    printf("Enter the current head position : ");
    scanf("%d",&head);
    printf("Enter the size of disk : ");
    scanf("%d",&size);
    printf("Enter the previous position of disk arm  : ");
    scanf("%d",&pp);
    if(pp>head){
        tag = 0;
    } else {
        tag = 1;
    }
    cscan();
}