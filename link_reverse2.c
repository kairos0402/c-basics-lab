#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node* next;
};
struct node*  reverse_list(struct node* head){
    //三指针原地翻转是什么？prev cur next
    struct node* prev=NULL;//已反转的段的最后一位节点
    struct node* cur=head;//当前正在处理的节点
    while(cur!=NULL){
        struct node* next=cur->next;
        //把箭头反转
        cur->next=prev;
        prev=cur;
        cur=next;
    }
    return prev;
}
int main(){
    int n;
    struct node* head=NULL;
    struct node* tail=NULL;
    //首先尾插法建立链表
    while(scanf("%d",&n)==1&&n!=-1){
        struct node* p=(struct node*)malloc(sizeof(struct node));
        if(p==NULL){return 1;}
        p->data=n;
        p->next=NULL;
        if(head==NULL){
            head=p;
            tail=p;
        }
        else{
            tail->next=p;
            tail=p;
        }

    }
    //原地反转
    head=reverse_list(head);
    //输出
    struct node* c=head;
    while(c!=NULL){
        printf("%d ",c->data);
        c=c->next;
    }
    //释放
    c=head;
    while(c!=NULL){
        struct node* n=c->next;
        free(c);
        c=n;
    }
    return 0;
    

}
