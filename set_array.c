#include<stdio.h>
#include<stdlib.h>

#define max_size 100

typedef struct{
  int data[max_size];
  int size;
}Set;

void initSet(Set* s){
  s->size=0;
}

int search(Set* s,int element){
  for(int i=0;i<s->size;i++){
    if(s->data[i]==element)
      return i;
  }
  return -1;
}

void insert(Set* s, int element){
  if(s->size>max_size){
    printf("error : set is full \n");
    return ;
  }
  if(search(s,element)!=-1){
    printf("element already exists\n");
    return ;
  }
  s->data[s->size++]=element;
}

void deleteElement(Set *s,int element){
  int index=search(s,element);
  if(index==-1){
    printf("element not found \n");
    return ;
  }
  for(int i=index;i<s->size-1;i++){
    s->data[i]=s->data[i+1];
  }
  s->size--;
  printf("element deleted\n");
}

void display(const Set *s){
  printf("{ ");
  for(int i=0;i<s->size;i++){
    printf("%d",s->data[i]);
    if(i<s->size-1)
      printf(", ");
  }
  printf(" }\n");
}

Set setUnion(const Set *s1,const Set *s2){
  Set result;
  initSet(&result);
  for(int i=0;i<s1->size;i++)
    insert(&result,s1->data[i]);
  for(int i=0;i<s2->size;i++)
    insert(&result,s2->data[i]);
  return result;
}

Set setIntersection(Set *s1,Set *s2){
  Set result;
  initSet(&result);
  for(int i=0;i<s1->size;i++){
    if(search(s2,s1->data[i])!=-1)
      insert(&result,s1->data[i]);
  }
  return result;
}

Set setDifference(Set *s1,Set *s2){
  Set result;
  initSet(&result);
  for(int i=0;i<s1->size;i++){
    if(search(s2,s1->data[i])==-1)
      insert(&result,s1->data[i]);
  }
  return result;
}

int isSubset(const Set *s1,const Set *s2){
  for(int i=0;i<s1->size;i++){
    if(search(s2,s1->data[i]==-1)) return 0;
  }
  return 1;
}

int isEqual(const Set *s1,const Set *s2){
  if(s1->size!=s2->size) return 0;
  return isSubset(s1,s2);
}

int getCardinality(const Set *s){
  return s->size;
}

int main(){
  Set setA,setB,result,*targetSet=NULL;
  initSet(&setA);
  initSet(&setB);
  int choice,val,n,activeSet;
  while(1){
    printf("1.create set 2.insert 3.delete 4.search 5.display 6.union 7.intersection 8.difference 9.check_equality 10.check_subset 11.get cardinality 0.exit\n enter your choice");
    if(scanf("%d",&choice)!=1){
      printf("invalid input\n");
      break;
    }
    switch(choice){
      case 1:
        printf("select set to insert into 1 for set A , 2 for set B :");
        scanf("%d",&activeSet);
        targetSet=((activeSet==1)?&setA:&setB);
        printf("how many elements :");
        scanf("%d",&n);
        printf("enter the elements : ");
        for(int i=0;i<n;i++){
          scanf("%d",&val);
          insert(targetSet,val);
        }
        printf("set updated\n");
        break;
      case 2:
        printf("select set to insert into 1 for set A , 2 for set B :");
        scanf("%d",&activeSet);
        targetSet=(activeSet==1)?&setA:&setB;
        printf("enter the element to be inserted :");
        scanf("%d",&val);
        insert(targetSet,val);
        break;
      case 3:
        printf("select set to insert into 1 for set A , 2 for set B :");
        scanf("%d",&activeSet);
        Set *targetSet=(activeSet==1)?&setA:&setB;
        printf("enter the element to be deleted :");
        scanf("%d",&val);
        deleteElement(targetSet,val);
        break;
      case 4:
        printf("select set to insert into 1 for set A , 2 for set B :");
        scanf("%d",&activeSet);
        targetSet=(activeSet==1)?&setA:&setB;
        printf("enter the element to be searched :");
        scanf("%d",&val);
        int idx=search(targetSet,val);
        if(idx!=-1){
          printf("element %d found at position %d \n",val,idx);
        }
        else printf("element not found");
        break;
      case 5:
        printf("Set A : ");
        display(&setA);
        printf("Set B : ");
        display(&setB);
        break;
      case 6:
        result=setUnion(&setA,&setB);
        printf("union of set A and B ");
        display(&result);
        break;
      case 7:
        result=setIntersection(&setA,&setB);
        printf("Intersection of set A and B ");
        display(&result);
        break;
      case 8:
        result=setDifference(&setA,&setB);
        printf("Difference of set A and B ");
        display(&result);
        break;
      case 9:
        if(isEqual(&setA,&setB))
          printf("set A and set B are equal\n");
        else printf("sets are not equal \n");
        break;
      case 10:
        printf("check 1. set A is sub set of B \t 2. set B is subset of set A :");
        scanf("%d",&val);
        if(val==1) printf("is A is a subset of B? %s",isSubset(&setA,&setB)?"yes":"no");
        else printf("is B is a subset of A? %s",isSubset(&setB,&setA)?"yes":"no");
        break;
      case 11:
        printf("cardinality of set A : %d\n",getCardinality(&setA));
        printf("cardinality of set B : %d\n",getCardinality(&setB));
        break;
      case 0:
        printf("exit");
        return 0;
      default:printf("invalid choice");
    }
  }
  return 0;
}