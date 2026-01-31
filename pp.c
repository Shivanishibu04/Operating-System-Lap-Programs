#include<stdio.h>
#include<stdlib.h>

struct process{
    int ID,AT,BT,P,CT,TT,WT,status;
}P[20],temp;

void main(){
    int i,j,n,time=0,min,num,b[20],gantt[100],p=0;
    float wt=0.0,tt=0.0;
    printf("Enter number of processes: ");
    scanf("%d",&n);
    printf("Enter their AT,BT and Priority\n");
    for(i=0;i<n;i++){
        P[i].ID=i+1;
        printf("P%d: ",P[i].ID);
        scanf("%d %d %d",&P[i].AT,&P[i].BT,&P[i].P);
    }

    for(i=0;i<n;i++){
        for(j=0;j<n-i-1;j++){
            if(P[j].AT>P[j+1].AT){
                temp=P[j];
                P[j]=P[j+1];
                P[j+1]=temp;
            }
        }
    }

    for(i=0;i<n;i++){
        b[i]=P[i].BT;
    }

    printf("\nGANTT CHART\n");
    gantt[p++]=0;
    num=n;
    while(num>0){
        min=100;
        for(i=0;i<n;i++)
            if(P[i].status==0 && P[i].AT<=time){
                min=i;
                break;
            } 

        for(i=0;i<n;i++){
            if(P[i].status==0 && P[i].AT<=time){
                if(P[i].P<P[min].P)
                    min=i;
                else if(P[i].P==P[min].P && P[i].AT<P[min].AT)
                    min=i;
            }
        }
        if(min==100){
            for(i=0;i<n;i++){
                if(P[i].status==0){
                    break;
                }
            }
            time=P[i].AT;
            gantt[p++]=0000;
            gantt[p++]=time;

        }
        else{
            P[min].BT=P[min].BT-1;
            if(P[min].BT==0){
                P[min].status=1;
                num--;
                P[min].CT=time+1;
                P[min].TT=P[min].CT-P[min].AT;
                P[min].WT=P[min].TT-b[min];
            }
            time=time+1;
            if(gantt[p-2]==P[min].ID){
                gantt[p-1]=time;
            }
            else{
                gantt[p++]=P[min].ID;
                gantt[p++]=time;
            }
        }
    }

    for(i=0;i<p;i++){
        if(i%2!=0)
            if(gantt[i]!=0000)
                printf(" | P%d | ",gantt[i]);
            else
                printf(" | idle | ");
        else
            printf("%d",gantt[i]);
    }
    printf("\n");

    printf("\nProcess\tAT\tBT\tPriority\tCT\tTT\tWT\n");
    for(i=0;i<n;i++){
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\t%d\n",P[i].ID,P[i].AT,b[i],P[i].P,P[i].CT,P[i].TT,P[i].WT);
    }

    for(i=0;i<n;i++){
        wt+=P[i].WT;
        tt+=P[i].TT;
    }
    printf("\nAverage waiting time: %f\n",wt/n);
    printf("Average turnaround time: %f\n",tt/n);
}