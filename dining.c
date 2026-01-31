#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<semaphore.h>
#include<pthread.h>
#define N 5
sem_t room;
sem_t chop[N];
void *philosopher(void *num){
int n=*(int *)num;
while(1){
sem_wait(&room);
printf("philosopher %d is hungry\n",n);
sem_wait(&chop[n]);
sem_wait(&chop[(n+1)%N]);
printf("philosopher %d is eating\n",n);
sleep(2);
printf("philosopher %d is thinking\n",n);
sem_post(&chop[(n+1)%N]);
sem_post(&chop[n]);
sem_post(&room);
}
}

void main(){
pthread_t pid[N];
int a[N];
for(int i=0;i<N;i++){
printf("philosopher %d is thinking\n",i);
}
sem_init(&room,0,N-1);
for(int i=0;i<N;++i){
a[i]=i;
sem_init(&chop[i],0,1);
pthread_create(&pid[i],NULL,philosopher,(void *)&a[i]);
}
for(int i=0;i<N;++i){
pthread_join(pid[i],NULL);
}
printf("\n");
}