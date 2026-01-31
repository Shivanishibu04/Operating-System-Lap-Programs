#include<stdio.h>

int n,m;
int allocation[50][50],max[50][50],finish[50],available[50],resType[50],need[50][50],w[50],seq[50];
int safety(){
    for(int i =0; i<n;i++){
       for(int j=0; j<m; j++){
    need[i][j] = max[i][j] - allocation[i][j];
      }
   }
  for(int i=0; i<n; i++){
    finish[n] = 0;
  }
  int ind = 0;
    for(int j=0; j<m; j++){
     w[j] = available[j];
  }
 
  int flag;
  for(int l=0; l<m; l++){
  for(int k =0; k<n; k++){
      if(finish[k] == 0){
        flag = 0;
        for(int j =0; j<m; j++){
          if(need[k][j] > w[j]){
            flag = 1;
            break;
          }
       }
       if(flag == 0){
         finish[k] = 1;
         seq[ind++] = k+1;
         for(int y=0; y<m; y++){
           w[y] = w[y] + allocation[k][y];
         }
       }
     }
  }
}

  int f = 1;
  for(int i =0; i<n; i++){
    if(finish[i] == 0){
       f = 0;
       printf("The state is not safe\n");
       return 0;
    }
  }
  if(f != 0){
    printf("The given state is safe. \nThe sequence of execution is :\n");
    printf("P%d",seq[0]);
    for(int i = 1; i<n; i++){
      printf(" -> P%d",seq[i]);
    }
    printf("\n");
    return 1;
  }
}
 
int main(){
  int s;
  printf("Enter the number of processes : ");
  scanf("%d",&n);
  printf("Enter the number of resource type : ");
  scanf("%d",&m);
  printf("Enter the maximum instances of resource needed for each process :\n");
  for(int i =0; i<n;i++){
    printf("P%d : ",i+1);
    for(int j=0; j<m; j++){
      scanf("%d",&max[i][j]);
  }
 }
  printf("Enter the number of instances of each resource type allocated to processes :\n");
  for(int i =0; i<n;i++){
  printf("P%d : ",i+1);
    for(int j=0; j<m; j++){
      scanf("%d",&allocation[i][j]);
   }
 }
 printf("Enter the nuber of available resources : \n");
 for(int i = 0; i<m; i++){
   scanf("%d",&available[i]);
 }

  s = safety();
  if(s == 1){
  int check,r,p,y;
  printf("Does any process rquest for more resources (1 : yes/ 0 : No) : ");
  scanf("%d", &check);
  if(check == 1){
    printf("Enter the number of processes requesting for resource : ");
    scanf("%d", &r);
    for(int i =0; i<r; i++){
      printf("Enter the process whose requesting resources : ");
      scanf("%d", &p);
      printf("Enter the instances requested :\n");
      for(int l = 0; l<m; l++){
        scanf("%d", &y);
        allocation[p-1][l] = allocation[p-1][l] + y;
        available[l] = available[l] - y;
     }
   }
   safety();
 }    
}  
  return 0;
}

 