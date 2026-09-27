//check whether a character is alphabet or not

#include<stdio.h>

int main(){
  char a;
  printf("enter the character : ");
  scanf("%c",&a);
  if(((int)a>=65&&(int)a<=90)||((int)a>=97&&(int)a<=122))
    printf("the entered character is Alphabet \n");
  else printf("the entered character is not an alphabet \n");
  
  return 0;
}
