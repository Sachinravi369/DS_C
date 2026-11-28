#include<stdio.h>

#define max 100
int matrix[max][max];
int visited[max];
int N=0;

int validate();

void graphCreation(){
    int l,n,v;
    printf("enter the number of vertices : ");
    scanf("%d",&n);
    if(n<1||n>100){
        printf("invalid number\n");
        return;
    }
    N=n;
    for(int i=0;i<n;i++){
        printf("enter the number of vertices that are connected to vertex %d :",i);
        scanf("%d",&l);
        if(l>=0&&l<n){
            for(int j=0;j<l;j++){
                printf("enter the vertices that are connected to vertex %d :",i);
                scanf("%d",&v);
                if(v!=i&&v>=0&&v<n){
                    matrix[i][v]=1;
                }else{
                    printf("wrong vertex\n");
                }
            }
        }else{
            printf("wrong number of vertex\n");
        }
    }
    /*
    if(!validate()){
        printf("wrong graph\n");
        return;
    }
    printf("graph created\n");
    return;
    */
    validate();
}

int validate(){
    int n=N;
    int flag=1;
    for(int i=0;i<n;i++){
        if(matrix[i][i]!=0){
            //return 0;
            printf("wrong graph\n");
        }
    }
    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){
            if(matrix[i][j]!=matrix[j][i]){
                return 0;
            }
        }
    }
    //return 1;
    printf("graph is complete\n");
}

void displayMatrix(){
    int n=N;
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++)
            printf("%d  ",matrix[i][j]);
        printf("\n");
    }
}

void insertEdge(){
    int a,b;
    int n=N;
    printf("enter the edge(vetex that connect) : ");
    scanf("%d %d",&a,&b);
    if(a<0||a>=n||b<0||b>=n){
        printf("wrong vertex\n");
        return;
    }
    matrix[a][b]=1;
    matrix[b][a]=1;
    return;
}

void dfs(int v){
    if(v<0||v>=N){
        return;
    }
    visited[v]=1;
    printf("%d",v);
    for(int j=0;j<N;j++){
        if(matrix[v][j]==1&&visited[j]==0){
            dfs(j);
        }
    }
}

void bfs(int v){
    
    for(int i=0;i<N;i++)
        visited[i]=0;
    int n=N;
    int queue[n],front=-1,rear=-1;
    void enqueue(int x){
        if(front==-1){
            front=0;
            rear=0;
            queue[front]=x;
            return;
        }
        if((front+1)%n==rear){
            printf("queue full");
            return;
        }
        front=(front+1)%n;
        queue[front]=x;
    }
    int dequeue(){
        if(rear==-1){
            return -1;
        }
        int x=queue[rear];
        if(rear==front){
            front=-1;
            rear=-1;
            return x;
        }
        rear=(rear+1)%n;
        return x;
    }

    visited[v]=1;
    enqueue(v);
    while(rear!=-1){
        v=dequeue();
        printf("%d",v);
        for(int j=0;j<n;j++){
            if(matrix[v][j]==1&&visited[j]==0){
                visited[j]=1;
                enqueue(j);
                printf("e%d",j);
            }
        }
    }
    
    
    
    
}

int main(){
    int choice;
    while(1){
        printf("1.create\n2.display\n3.insertEdge\n0.exit\n4.validate\n5.dfs\n6.bfs\nenter choice : ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                graphCreation();
                break;
            case 2:
                displayMatrix();
                break;
            case 3:
                insertEdge();
                break;
            case 4:
                validate();
                break;
            case 5:
                dfs(0);
                break;
            case 6:
                bfs(0);
                break;
            default:
                return 0;
        }
    }
    return 0;
}