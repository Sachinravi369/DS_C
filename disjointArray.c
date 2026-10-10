#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

int max=100;
int parent[100];
bool exists[100]={false};
int N=-1;


void createSet(int n){
    if(n>=max||n<0){
        printf("invalid number\n");
        return;
    }
    N=n;
    for (int i=0;i<=N;i++){
        parent[i]=i;
        exists[i]=true;
    }
}

void makeSet(int n){
    if(n>=max||n<0){
        printf("invalid input\n");
        return;
    }
    parent[n]=n;
    exists[n]=true;
    if(N<n){
        N=n;
    }
}

int find(int x){
    if(exists[x]==false){
        printf("invalid input\n");
        return -1;
    }
    if(parent[x]==x){
        return x;
    }
    return find(parent[x]);
}

void unionSet(int a, int b){
    if(exists[a]==false||exists[b]==false){
        printf("invalid input\n");
        return;
    }
    int rootA=find(a);
    int rootB=find(b);
    parent[rootA]=rootB;
}

void display(){
    if(N==-1){
        printf("empty\n");
        return;
    }
    for(int i=0;i<=N;i++){
        if(exists[i]==true){
            printf("%d -> %d\n",i,parent[i]);
        }
    }
}

void display2(){
    if(N==-1){
        printf("empty\n");
        return;
    }
    bool disp[100]={false};
    for(int i=0;i<=N;i++){
        if(exists[i]==true){
            if(disp[find(i)]==false){
                printf("(%d) - > { ",find(i));
                for(int j=0;j<=N;j++){
                    if(exists[j]==true){
                        if(find(i)==find(j)){
                            printf(" %d, ",j);
                        }
                    }
                }
                printf(" } \n");
                disp[find(i)]=true;
            }
        }
    }
}

void sample1(){
    //display();
    createSet(10);
    display();
    makeSet(20);
    display();
    printf("root of 20 is %d\n",find(20));
    unionSet(5,6);
    unionSet(6,20);
    display2();
}

int main(){
    sample1();
    return 0;
}