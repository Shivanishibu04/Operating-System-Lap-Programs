#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Process {
    char name[20];
    int at, tt, bt, wt, status, left, ct, pr;
}temp;
struct Done {
    char name[20];
    int st, ct;
} d[20];

int q[100], front = -1, rear = -1, num;

void enqueue(int j) {
    if (front == -1 && rear == -1) {
        front++;
    }
    rear++;
    q[rear] = j;
}

int dequeue() {
    int item;
    item = q[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else {
        front++;
    }
}
void gantt() {
    printf("\n\nGANTT CHART\n ");
    for (int k = 0; k < num; k++)
        printf("");
    printf("\n");
    for (int i = 0; i < num; i++)
        printf("|%s\t", d[i].name);
    printf(" |\n ");
    for (int k = 0; k < num; k++)
        printf("");
    printf("\n");
    for (int i = 0; i < num; i++)
        printf("%d\t", d[i].st);
        printf("%d\t\n",d[num-1].ct);
}
void round_robin(struct Process p[], int n, int t) {
    int i, j, ls, idle = 0, k, avwt = 0, avtt = 0;
    for(i=0;i<n-1;i++)                       
    {
    for(j=0;j<n-i-1;j++)
    {
      if(p[j].at > p[j+1].at)
      {
        temp = p[j];
        p[j] = p[j+1];
        p[j+1] = temp;
      }
    }
  }

    for (i = 0, num = 0, ls = 0; ls < n;) {
        for (j = 0; j < n; j++) {
            if (p[j].status == 0 && p[j].at <= i) {
                p[j].status = 1;
                enqueue(j);      
            }
        }

        if (idle == 0 && front == -1) {
            strcpy(d[num].name, "Idle");
            d[num].st = i;
            idle = 1;
            i++;
        } else if (front != -1) {
            if (idle == 1) {
                d[num].ct = i;
                num++;
                idle = 0;
            }
            k = dequeue();
            strcpy(d[num].name, p[k].name);
            d[num].st = i;
            if (p[k].left <= t) {
                d[num].ct = i + p[k].left;
                i = d[num].ct;
                p[k].ct = d[num].ct;
                p[k].tt = i - p[k].at;
                p[k].wt = p[k].tt - p[k].bt;
                p[k].status = 2;
                ls++;
                num++;
            } else if (p[k].left > t) {
                d[num].ct = i + t;
                i = d[num].ct;
                p[k].left = p[k].left - t;
                num++;
                for (j = 0; j < n; j++) {
                    if (p[j].status == 0 && p[j].at <= i) {
                        p[j].status = 1;
                        enqueue(j);
                    }
                }
                enqueue(k);
            }
        } else {
            i++;
        }
    }

    printf("\nPROCESS NAME\tCOMPLETION TIME (ms)\tWAITING TIME (ms)\tTURNAROUND TIME (ms)\n\n");
    for (i = 0; i < n; i++) {
        printf("    %s\t\t\t%d\t\t\t%d\t\t\t%d\n", p[i].name, p[i].ct, p[i].wt, p[i].tt);
        avwt += p[i].wt;
        avtt += p[i].tt;
    }
    printf("\n\nAVERAGE WAITING TIME : %f", ((float)avwt / n));
    printf("\nAVERAGE TURNAROUND TIME : %f\n", ((float)avtt / n));

    gantt();
}
void fcfs(struct Process p[],int n)
{
    int i,j,idle=0;
    float avwt=0,avtt=0;
    for(int i=0;i<n;i++)                       //Sorting based on at
  {
    for(int j=0;j<n-i-1;j++)
    {
      if(p[j].at > p[j+1].at)
      {
        temp = p[j];
        p[j] = p[j+1];
        p[j+1] = temp;
      }
    }
  }
  for(i=0,j=0,num=0;j<n;)              //Calculations
  {
    if(p[j].at<=i && p[j].status==0)
    {
      if(idle==1)
      {
        d[num].ct=i;
        num++;
        idle = 0;
      }
      strcpy(d[num].name,p[j].name);
      d[num].st = i;
      d[num].ct = i + p[j].bt;
      p[j].wt = d[num].st - p[j].at;
      p[j].tt = p[j].wt + p[j].bt;
      p[j].ct = d[num].ct;
      i = d[num].ct;
      p[j].status = 1;
      j++;
      num++;

    }
    else if(idle == 0)
    {
      strcpy(d[num].name,"Idle");
      d[num].st = i;
      i++;
      idle = 1;
    }
    else
    {
      i++;
    }
  }
  printf("\nPROCESS NAME\tCOMPLETION TIME (ms)\tWAITING TIME (ms)\tTURNAROUND TIME (ms)\n");
  for(int i=0;i<n;i++)
  {
    printf("    %s\t\t\t%d\t\t\t%d\t\t\t%d\n",p[i].name,p[i].ct,p[i].wt,p[i].tt);
    avwt+=p[i].wt;
    avtt+=p[i].tt;
  }
  gantt();

    printf("\n\nAVERAGE WAITING TIME : %f", (avwt / n));
    printf("\nAVERAGE TURNAROUND TIME : %f\n", (avtt / n));
}

void sjf(struct Process p[], int n) {
    int i, j, ls = 0, fnd = 0, min, idle = 0, twt = 0, ttt = 0;

    for (i = 0, ls = 0, num = 0, idle = 0; ls < n;) {
        for (j = 0, fnd = 0; j < n; j++) {
            if (i >= p[j].at && p[j].status == 0) {
                if (fnd == 0) {
                    min = j;
                    fnd = 1;
                } else if (fnd != 0 && p[min].bt > p[j].bt) {
                    min = j;
                }
            }
        }

        if (idle == 0 && fnd == 0) {
            strcpy(d[num].name, "Idle");
            d[num].st = i;
            i++;
            idle = 1;
        } else if (fnd == 1) {
            if (idle == 1) {
                d[num].ct = i;
                num++;
                idle = 0;
            }
            strcpy(d[num].name, p[min].name);
            p[min].status = 1;
            d[num].st = i;
            d[num].ct = i + p[min].bt;
            i = d[num].ct;
            p[min].ct = d[num].ct;
            p[min].tt = p[min].ct - p[min].at;
            p[min].wt = p[min].tt - p[min].bt;
            num++;
            ls++;
        } else {
            i++;
        }
    }

    printf("\nPROCESS NAME\tCOMPLETION TIME (ms)\tWAITING TIME (ms)\tTURNAROUND TIME (ms)\n\n");
    for (i = 0; i < n; i++) {
        printf("    %s\t\t\t%d\t\t\t%d\t\t\t%d\n", p[i].name, p[i].ct, p[i].wt, p[i].tt);
        twt += p[i].wt;
        ttt += p[i].tt;
    }
    gantt();
    printf("\nAVERAGE WAITING TIME : %f", ((float)twt / n));
    printf("\nAVERAGE TURNAROUND TIME : %f\n", ((float)ttt / n));
}

void priority(struct Process p[], int n) {
    int i, j, ls = 0, fnd = 0, min, idle = 0, twt = 0, ttt = 0;

    for (i = 0, ls = 0, num = 0, idle = 0; ls < n;) {
        for (j = 0, fnd = 0; j < n; j++) {
            if (i >= p[j].at && p[j].status == 0) {
                if (fnd == 0) {
                    min = j;
                    fnd = 1;
                } else if (fnd != 0 && p[min].pr > p[j].pr) {
                    min = j;
                }
            }
        }

        if (idle == 0 && fnd == 0) {
            strcpy(d[num].name, "Idle");
            d[num].st = i;
            i++;
            idle = 1;
        } else if (fnd == 1) {
            if (idle == 1) {
                d[num].ct = i;
                num++;
                idle = 0;
            }
            strcpy(d[num].name, p[min].name);
            p[min].status = 1;
            d[num].st = i;
            d[num].ct = i + p[min].bt;
            i = d[num].ct;
            p[min].ct = d[num].ct;
            p[min].tt = p[min].ct - p[min].at;
            p[min].wt = p[min].tt - p[min].bt;
            num++;
            ls++;
        } else {
            i++;
        }
    }

    printf("\nPROCESS NAME\tCOMPLETION TIME (ms)\tWAITING TIME (ms)\tTURNAROUND TIME (ms)\n\n");
    for (i = 0; i < n; i++) {
        printf("    %s\t\t\t%d\t\t\t%d\t\t\t%d\n", p[i].name, p[i].ct, p[i].wt, p[i].tt);
        twt += p[i].wt;
        ttt += p[i].tt;
    }
    gantt();
    printf("\nAVERAGE WAITING TIME : %f", ((float)twt / n));
    printf("\nAVERAGE TURNAROUND TIME : %f\n", ((float)ttt / n));
}

int main() {
    int ch, n, tq;

    while (1) {
        printf("\n\t--- Scheduling Algorithms ---");
        printf("\n\t1. FCFS\n\t2. SJF\n\t3. Priority\n\t4. Round Robin\n\t5. Exit");
        printf("\n\t Enter your choice: ");
        scanf("%d", &ch);

        if (ch == 5) {
            exit(0);
        }

        printf("ENTER THE NUMBER OF PROCESSES : ");
        scanf("%d", &n);

        struct Process p[n];
        for (int i = 0; i < n; i++) {
            printf("\nENTER DETAILS OF PROCESS %d", i + 1);
            printf("\nPROCESS NAME : ");
            scanf(" %s", p[i].name);
            printf("ARRIVAL TIME : ");
            scanf("%d", &p[i].at);
            printf("BURST TIME : ");
            scanf("%d", &p[i].bt);
            p[i].status = 0;
            p[i].left = p[i].bt;

            // Additional priority input for Priority scheduling
            if (ch == 3) {
                printf("PRIORITY : ");
                scanf("%d", &p[i].pr);
            }
            
        }

        switch (ch) {
            case 1:
                fcfs(p, n);
                break;
            case 2:
                sjf(p, n);
                break;
            case 3:
                priority(p, n);
                break;
            case 4:
                printf("\n\tEnter the Time Quantum: ");
                scanf("%d", &tq);
                round_robin(p, n, tq);
                break;
            default:
                printf("\nInvalid Choice…..!");
        }
    }

    return 0;
}