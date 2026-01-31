#include<stdio.h>

int buffer[100];
int size;
int in=0,out=0;
void producer (){
  if((in+1)%size == out){
    printf("Buffer is full.\n");
  } else {
    int item;
    printf("Enter item to add into buffer : ");
    scanf("%d",&item);
    buffer[in]=item;
    in=((in+1)%size);
  }
}
void consumer(){
  if(in==out){
    printf("Buffer is empty\n");
  } else {
    printf("%d is consumed\n",buffer[out]);
    out=(out+1)%size;
  }
}
int main(){
  printf("Enter the size of buffer : ");
  scanf("%d", &size);
  int choice;
    do{
         printf("Menu\n1.Produce\n2.Consume\n3.Exit\nEnter your choice : \n");
         scanf("%d",&choice);
         switch(choice){
            case 1 :producer();
                    break;
            case 2 : consumer();
                     break;
            case 3 : printf("Exiting...\n");
                     break;
            default : printf("Invalid Entry.Please try again.\n");
         }
    }while(choice != 3);
   return 0;
}