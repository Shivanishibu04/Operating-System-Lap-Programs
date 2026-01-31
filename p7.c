#include<stdio.h>
#include<stdlib.h>

int req[100];
int n,head;

void fcfs(){
    int headmov = 0;
    printf("Order : %d ",head);
    for(int i=0;i<n;i++){
        headmov=headmov+abs(req[i]-head);
        head=req[i];
        printf("%d ",head);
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
    fcfs();
}