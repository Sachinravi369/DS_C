//display fibonacci series

#include<stdio.h>

int main(){
  int f=0,s=1,t=1,n;
  printf("enter the limit : ");
  scanf("%d",&n);
  for(int i=0;i<n;i++){
    printf("%d ",f);
    f=s;
    s=t;
    t=f+s;
  }
  
  return 0;
}
