#include<string.h>
#include<stdio.h>
int n, num, tq;
struct process{
    char name[6];
    int at,bt,tt,wt,ct;
    int status, ss, sr, sp,pr, rt;
}p[20],temp;
struct gc{
    char  name[6];
    int st, et;
}d[30];

void fcfs(){
    int idle = 0, i, j;
    float  ttt = 0, twt = 0;
    for(i = 0; i<n-1; i++){
        for(j = 0; j<n-1-i; j++){
            if(p[j].at>p[j+1].at){
                temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
            }
        }
    }
    for(i=0,j=0,num=0; j<n;){
        if(p[j].at<= i && p[j].status == 0){
            if(idle == 1){
                d[num].et = i;
                num++;
                idle = 0;
            }
            strcpy(d[num].name, p[j].name);
            d[num].st = i;
            d[num].et = i +p[j].bt;
            p[j].ct = d[num].et;
            p[j].wt = d[num].st - p[j].at;
            p[j].tt = p[j].wt + p[j].bt;
            p[j].status = 1;
            j++;
            num++; 
        } else if( idle == 0){
            strcpy(d[num].name, "idle");
            d[num].st = i;
            idle  = i;
        }else 
            i++;
    }
}

void sjf(){
    int i, j, ls, min, fnd, idle;
    for(i =0, ls=0,num = 0, idle = 0; ls<n;){
        for(j =0, fnd = 0; j<n; j++){
            if(i>=p[j].at && p[j].ss == 0){
                if(fnd == 0){
                    min = j;
                    fnd = 1;
                } else if(fnd != 0 && p[min].bt>p[j].bt){
                    min = j;
                }
            }
        }
        if(idle == 0 && fnd == 0){
            strcpy(d[num].name, "idle");
            d[num].st = i;
            idle = 1;
        } else if(fnd == 1){
            if(idle == 1){
                d[num].et = i;
                num++;
                idle = 0;
            }
            strcpy(d[num].name, p[min].name);
            p[min].ss = 1;
            d[num].st = i;
            d[num].et = i + p[min].bt;
            i = d[num].et;
            p[min].ct = d[num].et;
            p[min].tt = p[min].ct - p[min].at;
            p[min].wt = p[min].tt - p[min].bt;
            num++;
            ls++;      
        } else 
            i++;
    }
}
void priority(){
    int i, j, ls, min, fnd, idle;
    for(i = 0, ls=0, num=0, idle = 0; ls<n;){
        for(j = 0, fnd = 0; j<n; j++){
            if(i >= p[j].at && p[j].sp == 0){
                if(fnd == 0){
                    min = j;
                    fnd = 1;
                } else if(p[min].pr> p[j].pr){
                    min = j;
                }
            }
        }
        if(idle == 0 && fnd == 0){
		strcpy(d[num].name,"idle");
		d[num].st=i;
		i++;
		idle=1;
        } else if(fnd==1){
		    if(idle==1){
 			  d[num].et=i;
			  num++;
			  idle=0;
		    }
		    strcpy(d[num].name,p[min].name);
		    p[min].sp=1;
		    d[num].st=i;
		    d[num].et=i+p[min].bt;
		    i=d[num].et;
		    p[min].ct=d[num].et;
		    p[min].tt=p[min].ct-p[min].at;
		    p[min].wt=p[min].tt-p[min].bt;
		    num++;
		    ls++;
	    }
	    else
		    i++;
    }
}
int q[30],front=-1,rear=-1;
void pushq(int x)
{
	if(front==-1 && rear==-1)
 		front++;
	rear++;
	q[rear]=x;
}
int popq()
{
	int x;
	x=q[front];
	if(front==rear)
	{
		front=-1;
		rear=-1;
	}
	else
	{
		front++;
	}
	return(x);
}
void roundrobin() {
	int i,j,idle=0,k,ls;
	for(i=0;i<n-1;i++)
	{
		for(j=0;j<n-i-1;j++)
		{
			if(p[j].at>p[j+1].at)
			{
				temp=p[j];
				p[j]=p[j+1];
				p[j+1]=temp;
			}
		}
	}
	for(i=0, ls=0, num=0; ls<n;){
		for(j=0;j<n;j++){
			if(p[j].sr==0 && p[j].at<=i){
				p[j].sr=1;
				pushq(j);
			}
		}
		if(front==-1 && idle==0)
		{
			strcpy(d[num].name,"idle");
			d[num].st=i;
			idle=1;
			i++;
		}
		else if(front!=-1)
		{
			if(idle==1)
			{
				d[num].et=i;
				num++;
				idle=0;
			}
			k=popq();
			strcpy(d[num].name,p[k].name);
			d[num].st=i;
			if(p[k].rt<=tq){
				d[num].et=i+p[k].rt;
				i=d[num].et;
				p[k].ct=d[num].et;
				p[k].tt=i-p[k].at;
				p[k].wt=p[k].tt-p[k].bt;
				p[k].sr=2;
				ls++;
				num++;
			} else if(p[k].rt>tq) {
				d[num].et=i+tq;
				i=d[num].et;
				p[k].rt=p[k].rt-tq;
				num++;
				for(j=0;j<n;j++){
					if(p[j].sr == 0 && p[j].at <= i){
                        p[j].sr=1;
					    pushq(j);
					}
				}
				pushq(k);
			}
		}
	else
		i++;
	}
}
void main()
{
	int c,i,k;
	float ttt=0,twt=0;
	while(1)
	{
		printf("\nMENU\n1.FCFS\n2.SJF\n3.PRIORITY\n4.ROUND ROBIN\n5.EXIT\nEnter choice:");
		scanf("%d",&c);
		if(c==5)
			break;
		else if(c==1)
		{
			printf("\nEnter the no. of processes:");
			scanf("%d",&n);
			for(i=0;i<n;i++)
			{
				printf("\nprocess id of process%d:",i+1);
				scanf("%s",p[i].name);
				printf("arrival time:");
				scanf("%d",&p[i].at);
				printf("burst time");
				scanf("%d",&p[i].bt);
				p[i].status=0;
			}
			fcfs();
		}
		else if(c==2)
		{
			printf("\nEnter the no. of processes:");
			scanf("%d",&n);
			for(i=0;i<n;i++)
			{
				printf("\nprocess id of process%d:",i+1);
				scanf("%s",p[i].name);
				printf("arrival time:");
				scanf("%d",&p[i].at);
				printf("burst time");
				scanf("%d",&p[i].bt);
				p[i].ss=0;
			}
			sjf();
		}
		else if(c==3)
		{
			printf("\nEnter the no. of processes:");
			scanf("%d",&n);
			for(i=0;i<n;i++)
			{
				printf("\nprocess id of process%d:",i+1);
				scanf("%s",p[i].name);
				printf("arrival time:");
				scanf("%d",&p[i].at);
				printf("burst time");
				scanf("%d",&p[i].bt);
				printf("priority");
				scanf("%d",&p[i].pr);
				p[i].sp=0;
			}
			priority();
		}
		else if(c==4)
		{
			printf("\nEnter the no. of processes:");
			scanf("%d",&n);
			for(i=0;i<n;i++)
			{
				printf("\nprocess id of process%d:",i+1);
				scanf("%s",p[i].name);
				printf("arrival time:");
				scanf("%d",&p[i].at);
				printf("burst time");
				scanf("%d",&p[i].bt);
				p[i].sr=0;
				p[i].rt=p[i].bt;
			}
			printf("time quantum");
			scanf("%d",&tq);
			roundrobin();
		}
		float ttt=0,twt=0;
		printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
		for(k=0;k<n;k++){
			printf("%s\t%d\t%d\t%d\t%d\t%d\n",p[k].name,p[k].bt,p[k].ct,p[k].tt,p[k].wt);
			ttt=ttt+p[k].tt;
			twt=twt+p[k].wt;
		}
		printf("Gantt chart\n");
		for(k=0;k<num;k++)
		printf("_");
		printf("\n");
		for(k=0;k<num;k++)
		printf("|%s\t",d[k].name);
		printf("|\n");
		for(k=0;k<num;k++)
		printf("%d\t",d[k].st);
		printf("%d\n",d[k-1].et);
		float atat=ttt/n;
		float awt=twt/n;
		printf("\nAverage turn around time:%f",atat);
		printf("\nAverage waiting time:%f",awt);
		}
	}