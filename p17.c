#include<stdio.h>
#include<stdlib.h>

struct process{
    int ID,AT,BT,CT,WT,TT,status;
};
struct process p[20],temp;
int n;
int queue[100],front=-1,rear=-1;
void enqueue(int item){
    if(front==-1 && rear==-1){
        front=0;
        rear=0;
    } else {
        rear++;
    }
    queue[rear]=item;
}

int dequeue(){
    int item=queue[front];
    if(front==-1){
        return -1;
    } else if(front==rear){
        front=-1;
        rear=-1;
    }else {
        front++;
    }
    return item;
}
int main(){
    int i,j,k,min,num,tq;
    int time=0,ind=0;
    float tt=0,wt=0;
    printf("Enter the number of processes :");
    scanf("%d",&n);
    printf("Enter the AT and BT : \n");
    for(i=0;i<n;i++){
        p[i].ID = i+1;
        printf("P%d : ",i+1);
        scanf("%d %d",&p[i].AT,&p[i].BT);
        p[i].status=0;
    }
    printf("Enter time quantum : ");
    scanf("%d",&tq);
    for(i=0;i<n-1;i++){
        for(j=0;j<n-1-i;j++){
            if(p[j].AT > p[j+1].AT){
                temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }
    int b[100];
     for(i=0; i<n; i++){
        b[i] = p[i].BT;
    }
    int gantt[100];
    gantt[ind++]=0;
    num=n;
    
    for(i=0;i<n;i++){
        if(p[i].status==0 && p[i].AT<= time){
            enqueue(i);
        }
    }
    
    while(num>0){
        k=dequeue();
        if(k==-1){
            for(i=0;i<n;i++){
                if(p[i].status==0){
                    break;
                }
            }
            time=p[i].AT;
            enqueue(i);
            gantt[ind++]=0000;
            gantt[ind++]=time;
        } else {
            if(p[k].BT<=tq){
                p[k].status=1;
                for(i=0;i<n;i++){
                    if(p[i].AT>time && p[i].AT<=time+p[k].BT){
                        enqueue(i);
                    }
                }
                time=time+p[k].BT;
                p[k].CT=time;
                p[k].TT=p[k].CT-p[k].AT;
                p[k].WT=p[k].TT-b[k];
                num--;
                gantt[ind++]=p[k].ID;
                gantt[ind++]=time;
            } else {
                p[k].BT=p[k].BT-tq;
                for(i=0;i<n;i++){
                    if(p[i].AT>time && p[i].AT<=time+tq){
                        enqueue(i);
                    }
                }
                time = time +tq;
                enqueue(k);
                gantt[ind++]=p[k].ID;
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