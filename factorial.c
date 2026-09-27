//find factorial of a number

#include<stdio.h>

int fact(int n){
  if (n<=1)
    return 1;
  return n*fact(n-1);
}

int main(){
  int n,f;
  printf("enter the number : ");
  scanf("%d",&n);
  f=fact(n);
  printf("factorial of a number %d is %d\n",n,f);
  return 0;
}
