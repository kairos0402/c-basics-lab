#include<stdio.h>
#include<stdlib.h>
struct node {
    int data;
    struct node* next;
};
int main(void){
    int n;
    int x;
    if(scanf("%d",&n)!=1||n<=0){return 1;}
    struct node* head=NULL;
    //建立链表
    for(int i=0;i<n;i++){
        if(scanf("%d",&x)!=1){return 1;}
        struct node* p=(struct node*)malloc(sizeof(struct node));
        if(p==NULL){return 1;}
        p->next=NULL;
        p->data=x;
        p->next=head;
        head=p;
    }
    //输出
    struct node* c=head;
    while(c!=NULL){
        printf("%d ",c->data);
        c=c->next;
    }
    struct node* cur=head;
    while(cur!=NULL){
        struct node* next=cur->next;
        free(cur);
        cur=next;
    }
    return 0;


}