#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};
typedef struct node node;

struct set{
    node *head;
};
typedef struct set set;

set* createset(){
    set *a;
    a=(set*)malloc(sizeof(set));
    a->head=NULL;
    return a;
}

node* createnode(int value) {
    node *newnode;
    newnode = (node*)malloc(sizeof(node));
    if (!newnode) {
        printf("memory allocation failed\n");
        exit(1);
    }
    newnode->data = value;
    newnode->next = NULL;
    return newnode;
}

node* insert(node *s,int value){
    if(s==NULL){
        s=createnode(value);
        return s;
    }
    node *temp=s;
    while(temp->next!=NULL){
        temp=temp->next;
    }
    temp->next=createnode(value);
    return s;
}

int search(node **s,int value){
    if (*s==NULL){
        return -1;
    }
    node *temp=*s;
    int i=0;
    while(temp!=NULL){
        if(temp->data==value)
            return i;
        temp=temp->next;
        i++;
    }
    return -1;
}

int search2(set **s,int value){
    if (*s==NULL||(*s)->head==NULL){
        return -1;
    }
    node *temp=(*s)->head;
    int i=0;
    while(temp!=NULL){
        if(temp->data==value)
            return i;
        temp=temp->next;
        i++;
    }
    return -1;
}

void insert2(node **s,int value){
    if(*s==NULL){
        *s=createnode(value);
        return;
    }
    if(search(s,value)!=-1){
        printf("item %d already exists\n",value);
        return;
    }
    node *temp=*s;
    while(temp->next!=NULL){
        temp=temp->next;
    }
    temp->next=createnode(value);
    return;
}

void insert3(set **s,int value){
    if(*s==NULL){
        *s=createset();
    }
    if((*s)->head==NULL){
        (*s)->head=createnode(value);
        return;
    }
    node *temp=(*s)->head;
    while(temp->next!=NULL){
        temp=temp->next;
    }
    temp->next=createnode(value);
    return;
}

void deleteitem(set **s,int value){
    if(*s==NULL||(*s)->head==NULL){
        printf("empty\n");
        return;
    }
    int pos=search2(s,value);
    if(pos==-1){
        printf("element %d does not exists\n",value);
        return;
    }
    if(pos==0){
        node *temp=(*s)->head,*x=(*s)->head;
        temp=temp->next;
        (*s)->head=temp;
        free(x);
        return;
    }
    node *x=(*s)->head;
    while(1){
        if(x->next->data==value){
            node *temp=x->next;
            x->next=x->next->next;
            free(temp);
            return;
        }
        x=x->next;
    }
}

void display2(set **s){
    if(*s==NULL||(*s)->head==NULL){
        printf("empty\n");
        return;
    }
    printf("elements are : ");
    node *temp=(*s)->head;
    while(temp!=NULL){
        printf("%d, ",temp->data);
        temp=temp->next;
    }
    printf("\n");
}

void display(node *s){
    if(!s){
        printf("empty\n");
        return;
    }
    printf("elements are : ");
    while(s!=NULL){
        printf("%d, ",s->data);
        s=s->next;
    }
    printf("\n");
}

void sample1(){
    node *s;
    s = createnode(5);
    printf("%d\n", s->data);
    free(s);
}

void sample2(){
    node *s=NULL;
    for(int i=0;i<5;i++){
        s=insert(s,i);
    }
    display(s);
}

void sample3(){
    node *s=NULL;
    for(int i=0;i<5;i++){
        insert2(&s,1);
    }
    display(s);
    printf("item 5 found at pos %d",search(&s,5));
}

void sample4(){
    set *a,*b;
    //a=createset();
    b=createset();
    for(int i=0;i<5;i++){
        insert3(&a,i);
        insert3(&b,i);
    }
    printf("set A ");
    display2(&a);
    printf("set B ");
    display2(&b);
    printf("item 4 found at pos %d\n",search2(&a,5));
    printf("item 4 found at pos %d\n",search2(&b,4)); 
    deleteitem(&a,1);
    printf("set A ");
    display2(&a);
}

int main() {
    sample4();
    return 0;
}