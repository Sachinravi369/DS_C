//find HCF of to number

#include<stdio.h>

int main(){
  int a,b,min,max;
  printf("enter two number : ");
  scanf("%d%d",&a,&b);
  //printf("%d%d",a,b);
  if(a<b){
    min=a;
    max=b;
  }
  else{
    min=b;
    max=a;
  }
  int i=1;
  while((min/i)>=1){
    if(max%(min/i)==0)
      break;
    i++;
  }
  printf("HCF of %d and %d is %d\n",a,b,(min/i));
  return 0;
}
