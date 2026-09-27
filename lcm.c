//find LCM of two numbers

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
  while(1){
    if ((max*i)%min==0)
      break;
    i++;
  }
  printf("LCM of %d and %d is %d\n",a,b,(max*i));
  return 0;
}
