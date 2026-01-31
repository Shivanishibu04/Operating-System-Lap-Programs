#include<stdio.h>
#include<stdlib.h>
float wt=0,tt=0;
struct process{
        int ID,AT,BT,CT,TT,WT,status,Prior;
    }P[20],temp;
void fcfs(){
        int i,j,n,time=0,min,num,gantt[100],p=0;
        float wt=0,tt=0;
        printf("Enter number of processes: ");
        scanf("%d",&n);
        printf("Enter their AT and BT\n");
        for(i=0;i<n;i++){
            P[i].ID=i+1;
            P[i].status = 0;
            printf("P%d: ",P[i].ID);
            scanf("%d %d",&P[i].AT,&P[i].BT);}
        for(i=0;i<n;i++){
            for(j=0;j<n-i-1;j++){
                if(P[j].AT>P[j+1].AT){
                    temp=P[j];
                    P[j]=P[j+1];
                    P[j+1]=temp;}} }
        gantt[p++]=0;
        for(i=0;i<n;i++){
            if(P[i].AT>time){
                time=P[i].AT;
                gantt[p++]=0000;
                gantt[p++]=time;
                i--;}
            else{
                time+=P[i].BT;
                P[i].CT=time;
                P[i].TT=P[i].CT-P[i].AT;
                P[i].WT=P[i].TT-P[i].BT;
                gantt[p++]=P[i].ID;
                gantt[p++]=time;}}
        printf("\nGANTT CHART\n");
        for(i=0;i<p;i++){
            if(i%2!=0)
                if(gantt[i]!=0000)
                    printf(" | P%d | ",gantt[i]);
                else
                    printf(" | idle | ");
            else
                printf("%d",gantt[i]);}
        printf("\n");
        printf("\nProcess\tAT\tBT\tCT\tTT\tWT\n");
        for(i=0;i<n;i++){
            printf("%d\t%d\t%d\t%d\t%d\t%d\n",P[i].ID,P[i].AT,P[i].BT,P[i].CT,P[i].TT,P[i].WT);}
        for(i=0;i<n;i++){
            wt+=P[i].WT;
            tt+=P[i].TT;}
        printf("\nAverage waiting time: %f\n",wt/n);
        printf("Average turnaround time: %f\n",tt/n);
    }

void sjf(){
        int i,j,n,time=0,min,num,gantt[100],p=0;
        float wt=0,tt=0;
        printf("Enter number of processes: ");
        scanf("%d",&n);
        printf("Enter their AT and BT\n");
        for(i=0;i<n;i++){
            P[i].ID=i+1;
            P[i].status = 0;
            printf("P%d: ",P[i].ID);
            scanf("%d %d",&P[i].AT,&P[i].BT);}
        for(i=0;i<n;i++){
            for(j=0;j<n-i-1;j++){
                if(P[j].AT>P[j+1].AT){
                    temp=P[j];
                    P[j]=P[j+1];
                    P[j+1]=temp;}} }
        gantt[p++]=0;
        num=n;
        while(num>0){
            min=100;
            for(i=0;i<n;i++){
                if(P[i].status==0 && P[i].AT<=time){
                    min=i;
                    break;}}
            for(i=0;i<n;i++){
                if(P[i].status==0 && P[i].AT<=time){
                    if(P[i].BT<P[min].BT){
                        min=i;}
                    else if(P[i].BT==P[min].BT && P[i].AT<P[min].AT){
                        min=i;}}}
            if(min==100){
                for(i=0;i<n;i++){
                    if(P[i].status==0)
                        break;}
                time=P[i].AT;
                gantt[p++]=0000;
                gantt[p++]=time; }
            else{
                time+=P[min].BT;
                P[min].CT=time;
                P[min].TT=P[min].CT-P[min].AT;
                P[min].WT=P[min].TT-P[min].BT;
                P[min].status=1;
                num--;
                gantt[p++]=P[min].ID;
                gantt[p++]=time;}}
        printf("\nGANTT CHART\n");
        for(i=0;i<p;i++){
            if(i%2!=0)
                if(gantt[i]!=0000)
                    printf(" | P%d | ",gantt[i]);
                else
                    printf(" | idle | ");
            else
                printf("%d",gantt[i]);}
        printf("\n");
        printf("\nProcess\tAT\tBT\tCT\tTT\tWT\n");
        for(i=0;i<n;i++){
            printf("%d\t%d\t%d\t%d\t%d\t%d\n",P[i].ID,P[i].AT,P[i].BT,P[i].CT,P[i].TT,P[i].WT);}
        for(i=0;i<n;i++){
            wt+=P[i].WT;
            tt+=P[i].TT;}
        printf("\nAverage waiting time: %f\n",wt/n);
        printf("Average turnaround time: %f\n",tt/n);
}
int queue[100],rear=-1,front=-1;
void enqueue(int item){
        if(front==-1 && rear==-1){
            front=rear=0;
            queue[rear]=item;}
        else{
            queue[++rear]=item;}}
    int dequeue(){
        int item;
        item=queue[front];
        if(front==-1){
            return-1;}
        if(front==rear){
            front=rear=-1;}
        else{
            front++;}
        return item;}
void rr(){
        int i,j,k,n,tq,time=0,num,b[20],gantt[100],p=0;
        float wt=0,tt=0;
        printf("Enter number of processes: ");
        scanf("%d",&n);
        printf("Enter their AT and BT\n");
        for(i=0;i<n;i++){
            P[i].ID=i+1;
            P[i].status = 0;
            printf("P%d: ",P[i].ID);
            scanf("%d %d",&P[i].AT,&P[i].BT);}
        printf("Enter time quantum: ");
        scanf("%d",&tq);
        for(i=0;i<n;i++){
            for(j=0;j<n-i-1;j++){
                if(P[j].AT>P[j+1].AT){
                    temp=P[j];
                    P[j]=P[j+1];
                    P[j+1]=temp;}}}
        for(i=0;i<n;i++){
            b[i]=P[i].BT;}
        printf("\nGANTT CHART\n");
        gantt[p++]=0;
        num=n;
        for(i=0;i<n;i++){
            if(P[i].status==0 && P[i].AT<=time){
                enqueue(i);}}
        while(num>0){
            k=dequeue();
            if(k==-1){
                for(i=0;i<n;i++){
                    if(P[i].status==0)
                        break;}
                enqueue(i);
                time=P[i].AT;
                gantt[p++]=0000;
                gantt[p++]=time; }
            else{
                if(P[k].BT<=tq){
                    P[k].status=1;
                    num--;
                    for(i=0;i<n;i++){
                        if(P[i].AT>time && P[i].AT<=time+P[k].BT){
                            enqueue(i);}}
                    time=time+P[k].BT;
                    P[k].CT=time;
                    P[k].TT=P[k].CT-P[k].AT;
                    P[k].WT=P[k].TT-b[k];
                    gantt[p++]=P[k].ID;
                    gantt[p++]=time;}
                else{
                    P[k].BT-=tq;
                    for(i=0;i<n;i++){
                        if(P[i].AT>time && P[i].AT<=time+tq){
                            enqueue(i);}}
                    time=time+tq;
                    enqueue(k);
                    gantt[p++]=P[k].ID;
                    gantt[p++]=time;}}}
        for(i=0;i<p;i++){
            if(i%2!=0)
                if(gantt[i]!=0000)
                    printf(" | P%d | ",gantt[i]);
                else
                    printf(" | idle | ");
            else
                printf("%d",gantt[i]);}
        printf("\n");
        printf("\nProcess\tAT\tBT\tCT\tTT\tWT\n");
        for(i=0;i<n;i++){
            printf("%d\t%d\t%d\t%d\t%d\t%d\n",P[i].ID,P[i].AT,b[i],P[i].CT,P[i].TT,P[i].WT);}
        for(i=0;i<n;i++){
            wt+=P[i].WT;
            tt+=P[i].TT;}
        printf("\nAverage waiting time: %f\n",wt/n);
        printf("Average turnaround time: %f\n",tt/n);}
void npp(){
    int i,j,n,time=0,min,num,gantt[100],p=0;
    float wt=0,tt=0;
    int np;
    printf("\nEnter the number of processes : ");
    scanf("%d",&np);
    printf("Enter the Arrival Time , Burst Time and Priority of each process\n");
    for(i=0;i<np;i++){
        P[i].ID=i+1;
        P[i].status = 0;
        printf("P%d : ",P[i].ID);
        scanf("%d %d %d",&P[i].AT,&P[i].BT,&P[i].Prior); }
    for(i=0;i<np;i++)
        for(j=i+1;j<np;j++)
            if(P[i].AT>P[j].AT){
                temp=P[i];
                P[i]=P[j];
                P[j]=temp;}
    gantt[p++]=0;
    num=np;
    while(num>0){
        min=100;
        for(i=0;i<np;i++)
            if(P[i].status==0 && P[i].AT<=time){
                min=i;
                break; }
        for(i=0;i<np;i++)
            if(P[i].status==0 && P[i].AT<=time){
                if(P[i].Prior<P[min].Prior)
                    min=i;
                else if(P[i].Prior==P[min].Prior && P[i].AT<P[min].AT)
                    min=i; }
        if(min==100){
            for(i=0;i<np;i++)
                if(P[i].status==0)
                    break;
            time=P[i].AT;
            gantt[p++]=0000;
            gantt[p++]=time;}
        else{
            time+=P[min].BT;
            P[min].CT=time;
            P[min].TT=P[min].CT-P[min].AT;
            P[min].WT=P[min].TT-P[min].BT;
            P[min].status=1;
            num--;
            gantt[p++]=P[min].ID;
            gantt[p++]=time;}}
    printf("\nGANTT CHART\n");
    for(i=0;i<p;i++){
        if(i%2!=0){
            if(gantt[i]!=0000)
                printf("| P%d |",gantt[i]);
            else
                printf("| IDLE |");}
        else
            printf("%d",gantt[i]); }
printf("\n\nProcess ID\tAT\tBT\tCT\tTT\tWT\n");
for(i=0;i<np;i++)
    printf("P%d\t\t%d\t%d\t%d\t%d\t%d\n",P[i].ID,P[i].AT,P[i].BT,P[i].CT,P[i].TT,P[i].WT);
for(i=0;i<np;i++){
    wt+=P[i].WT;
    tt+=P[i].TT;}
printf("Average Waiting Time : %f\n",wt/np);
printf("Average Turnaround Time : %f\n",tt/np);
}
void main(){
    int ch;
    do {
	printf("MENU\n1.FCFS\n2.SJF\n3.Round Robin\n4.Priority\n5.Exit\nEnter your choice: ");
	scanf("%d",&ch);
	switch(ch){
		case 1:fcfs();
			break;
		case 2:sjf();
			break;
		case 3:rr();
			break;
		case 4:npp();
			break;
		case 5:exit(0);
		default:printf("Invalid choice");}
    } while (ch != 4);
}