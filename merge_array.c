//merge two sorted array

#include<stdio.h>

int main(){
  int a[10],b[10],c[20],m,n;
  printf("enter the size of first array : ");
  scanf("%d",&n);
  printf("enter the first sorted array : ");
  for (int i=0; i<n ; i++)
    scanf("%d",&a[i]);
  printf("enter the size of second array : ");
  scanf("%d",&m);
  printf("enter the second sorted array : ");
  for (int i=0; i<m ; i++)
    scanf("%d",&b[i]);
  
  int i=0,j=0,k=0;
  while(i<n&&j<m){
    if(a[i]<b[j]){
      c[k]=a[i];
      i++;
    }
    else {
      c[k]=b[j];
      j++;
    }
    k++;
  }
  while(i<n){
    c[k]=a[i];
    i++;
    k++;
  }
  while(j<m){
    c[k]=b[j];
    k++;
    j++;
  }
  printf("the merged array is : ");
  for (i=0;i<k;i++)
    printf("%d ",c[i]);
  
  return 0;
}
