#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

int req[100];
int n,head;

void sstf(){
    int headmov = 0,i,j,k,temp,ind;
    int dif,count=0;

     printf("Order : %d ",head);
    int shed[100];
    for(i=0;i<n;i++){
        shed[i]=0;
    }
    while(1){
        dif = INT_MAX;
        for(j=0;j<n;j++){
           if(abs(head-req[j])<dif && shed[j] != 1){
            dif = abs(head-req[j]);
            ind = j;
           }
        }
        headmov = headmov+abs(head-req[ind]);
        shed[ind]=1;
        count++;
        head=req[ind];
        printf("%d ",head);
        if(count == n){
            break;
        }
    }
    printf("Total seek time = %d",headmov);  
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
    sstf();
}