#include<stdio.h>
#include<stdlib.h>

#define MAX 100
int parent[MAX];
int n=0;

void makeSet(int x){
  if(x>=0 && x<MAX){
    parent[x]=x;
  }
}

void createCollection(int size){
  if(size>MAX){
    printf("error size exeeds\n");
    return;
  }
  n=size;
  for(int i=0;i<n;i++){
    makeSet(i);
  }
  printf("created disjoint set \n");
}

int find(int x){
  if(x<0 || x>=n){
    return -1;
  }
  if(parent[x]==x){
    return x;
  }
  return parent[x]=find(parent[x]);
}

void unionSets(int x, int y){
  int rootX=find(x);
  int rootY= find(y);
  
  if(rootX==-1||rootY==-1){
    printf("invalid elements\n");
    return ;
  }
  
  if(rootX!=rootY){
    parent[rootY]=rootX;
    printf("union completed");
  }else{
    printf("elements are in same set ");
  }
}

void isSameSet(int x, int y){
  int rootX=find(x);
  int rootY= find(y);
  
  if(rootX==-1||rootY==-1){
    printf("invalid elements\n");
    return ;
  }
  if(rootX==rootY){
    printf("elements belong to same set\n");
  }else{
    printf("elements belongs to different set\n");
  }
}

void displayRepresentatives(){
  if (n==0){
    printf("collection is empty\n");
    return ;
  }
  printf("\n--representatives--\n");
  for(int i=0;i<n;i++){
    printf("%d\t%d\n",i,find(i));
  }
}

void dislayDisjointSets(){
  if(n==0){
    printf("collection is empty\n");
    return;
  }
  int visited[MAX]={0};
  
  for(int i=0;i<n;i++){
    int root=find(i);
    if(!visited[root]){
      printf("sets (root %d ):{ ",root);
      for(int j=0;j<n;j++){
        if(find(j)==root){
          printf("%d ",j);
        }
      }
      printf("}\n");
      visited[root]=1;
    }
  }
}

void insertElement(){
  if(n>+MAX){
    printf("cannot insert");
    return ;
  }
  int newElement = n;
  makeSet(newElement);
  n++;
  printf("inserted new element is singleton");
}

int countDisjointSets(){
  if(n==0) return 0;
  int count=0;
  for(int i=0;i<n;i++){
    if(parent[i]==i){
      count++;
    }
  }
  return count;
}

void displaySetSizes(){
  if(n==0){
    printf("collection is empty \n");
    return;
  }
  printf("cardinality \n");
  int size[MAX]={0};
  
  for(int i=0;i<n;i++){
    int root=find(i);
    size[root]++;
  }
  for(int i=0;i<n;i++){
    if(parent[i]==i){
      printf("set with root %d -> size %d \n",i,size[i]);
    }
  }
}

int main(){
  int choice,size,x,y;
  while(1){
    printf("\n--------\n1.create collection\n");
    printf("2.makeset \n");
    printf("3.find representative \n");
    printf("4. union \n");
    printf("5 check if two element belong to same set \n");
    printf("6 display representative of every element \n");
    printf("7 display all disjoint sets \n");
    printf("8 insert a new element and create singleton set\n");
    printf("9 total no of dis sets\n");
    printf("10 display cardinality \n");
    printf("11 exit \n");
    printf(" ");
    printf(" ");
    printf(" ");
    printf(" ");
    printf(" ");
    
    scanf("%d",&choice);
    
    switch(choice){
      case 1:
        printf("enter no of elements ");
        scanf("%d",&size);
        createCollection(size);
        break;
      case 2:
        printf("enter the index to make -set 0-%d",n-1);
        scanf("%d",&x);
        if(x>=0 && x<n){
          makeSet(x);
          printf("element initilized\n");
        }else {
          printf("invalid element \n");
        }
        break;
      case 3:
        printf("enter element to find root ");
        scanf("%d",&x);
        y=find(x);
        if(y==-1){
          printf("no such a element ");
        }else{
          printf("representation of element %d is %d\n",x,y);
        }
        break;
      case 4:
        printf("emter two element to find union ");
        scanf("%d %d",&x,&y);
        unionSets(x,y);
        break;
      case 5:
        printf("enter two element to check x,y");
        scanf("%d %d",&x,&y);
        isSameSet(x,y);
        break;
      case 6:
        displayRepresentatives();
        break;
      case 7:
        dislayDisjointSets();
        break;
      case 8:
        insertElement();
        break;
      case 9:
      printf("no of disjoint sets %d", countDisjointSets());
      break;
      case 10:
        displaySetSizes();
        break;
      case 11:
       return 0;
      default:
        break;
    }
  }
  return 0;
}
