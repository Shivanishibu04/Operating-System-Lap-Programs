#include<stdio.h>
#include<stdlib.h>

struct process{
    int ID,AT,BT,CT,WT,TT;
};
struct process p[20],temp;

int main(){
    int i,j,n,time = 0, ind = 0;
    float wt=0,tt=0;
    printf("Enter the number of processes : ");
    scanf("%d",&n);
    printf("Enter their AT and BT :\n");
    for(i=0; i<n; i++){
        p[i].ID=i+1;
        printf("P%d: ",p[i].ID);
        scanf("%d %d",&p[i].AT,&p[i].BT);    
    }
    for(i=0; i<n-1; i++){
        for(j=0; j<n-1-i; j++){
           if(p[j].AT>p[j+1].AT){
            temp = p[j];
            p[j] = p[j+1];
            p[j+1] = temp;
           }
        }    
    }
    int gantt[100];
    gantt[ind++] = 0;
    for(i=0; i<n; i++){
        if(p[i].AT>time){
            time = p[i].AT;
            gantt[ind++] = 0000;
            gantt[ind++] = time;
            i--;
        } else {
            time = time + p[i].BT;
            p[i].CT = time;
            p[i].TT = p[i].CT-p[i].AT;
            p[i].WT = p[i].TT-p[i].BT;
            gantt[ind++] = p[i].ID;
            gantt[ind++] = time;
        }
    }
    printf("GANTT CHART\n");
    for(i=0; i<ind; i++){
       if(i%2 != 0){
        if(gantt[i] != 0000){
            printf("|  P%d  |",gantt[i]);
        }else {
            printf("|  idle  |");
        }
       }else {
        printf("%d",gantt[i]);
       }
    }
    printf("\n");
        printf("\nProcess\tAT\tBT\tCT\tTT\tWT\n");
        for(i=0;i<n;i++){
            printf("%d\t%d\t%d\t%d\t%d\t%d\n",p[i].ID,p[i].AT,p[i].BT,p[i].CT,p[i].TT,p[i].WT);}
        for(i=0;i<n;i++){
            wt+=p[i].WT;
            tt+=p[i].TT;}
        printf("\nAverage waiting time: %f\n",wt/n);
        printf("Average turnaround time: %f\n",tt/n);
        return 0;
}
