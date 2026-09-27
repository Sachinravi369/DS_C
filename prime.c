//check a number is prime or not
#include<stdio.h>

int main(){
  int n,flag=1;
  printf("enter the number : ");
  scanf("%d",&n);
  
  for(int i=2;i<(n/2);i++){
    if(n%i==0){
      flag=0;
      break;
    }
  }
  if(flag) printf("the number %d is prime\n",n);
  else printf("the number %d is not prime\n",n);
  return 0;
}
