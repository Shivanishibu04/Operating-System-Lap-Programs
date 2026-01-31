#include<stdio.h>
#include<stdlib.h>

struct process{
    int ID,AT,BT,CT,WT,TT,status,prior;
};
struct process p[20],temp;
int n;

int main(){
    int i,j,k,min,num;
    int time=0,ind=0;
    float tt=0,wt=0;
    printf("Enter the number of processes :");
    scanf("%d",&n);
    printf("Enter the AT and BT and priority : \n");
    for(i=0;i<n;i++){
        p[i].ID = i+1;
        printf("P%d : ",i+1);
        scanf("%d %d %d",&p[i].AT,&p[i].BT,&p[i].prior);
        p[i].status=0;
    }

    for(i=0;i<n-1;i++){
        for(j=0;j<n-1-i;j++){
            if(p[j].AT > p[j+1].AT){
                temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }

    int gantt[100];
    gantt[ind++]=0;
    num=n;
    int b[100];
    for(i=0;i<n;i++){
        b[i]=p[i].BT;
    }
    while(num>0){
        min=100;
        for(i=0;i<n;i++){
            if(p[i].status==0 && p[i].AT <= time){
                min=i;
                break;
            }
        }
        for(i=0;i<n;i++){
            if(p[i].status==0 && p[i].AT<=time){
                if(p[i].prior<p[min].prior){
                    min=i;
                } else if(p[i].prior==p[min].prior && p[i].AT<p[min].AT){
                    min=i;
                }
            }
        }
        if(min==100){
            for(i=0;i<n;i++){
                if(p[i].status==0){
                    break;
                }
            }
            time=p[i].AT;
            gantt[ind++]=0000;
            gantt[ind++]=time;
        } else {
            p[min].BT=p[min].BT-1;
            time=time+1;
            if(p[min].BT==0){
                p[min].status=1;
                p[min].CT=time;
                p[min].TT=p[min].CT-p[min].AT;
                p[min].WT=p[min].TT-b[min];
                num--;
            }
            if(gantt[ind-2]==p[min].ID){
                gantt[ind-1]=time;
            }else {
                gantt[ind++]=p[min].ID;
                gantt[ind++]=time;
            }
        }
    }

    printf("GANTT CHART\n");
    for(i=0;i<ind;i++){
        if(i%2!=0){
            if(gantt[i]==0000){
                printf("| idle |");
            } else {
                printf("| P%d |",gantt[i]);
            }
        } else {
            printf("%d",gantt[i]);
        }
    }

    printf("\n");
        printf("\nProcess\tAT\tBT\tCT\tTT\tWT\n");
        for(i=0;i<n;i++){
            printf("%d\t%d\t%d\t%d\t%d\t%d\n",p[i].ID,p[i].AT,p[i].BT,p[i].CT,p[i].TT,p[i].WT);
            tt=tt+p[i].TT;
            wt=wt+p[i].WT;
        }
        printf("\nAverage waiting time: %f\n",wt/n);
        printf("Average turnaround time: %f\n",tt/n);
        return 0;
}