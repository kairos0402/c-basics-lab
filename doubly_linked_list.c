#include<stdio.h>
#include<stdlib.h>
//prev在其中怎么发挥作用？向后是next,向前是prev
struct node{
    int data;
    struct node* next;
    struct node* prev;
};
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2||n<=0||m<=0){return 1;}
    //建立双向列表
    struct node* head=NULL;
    struct node* tail=NULL;
    int x;
    for(int i=0;i<n;i++){
        if(scanf("%d",&x)!=1){return 1;}
        struct node* p=(struct node*)malloc(sizeof(struct node));
        if(p==NULL){return 1;}
        p->next=NULL;
        p->prev=NULL;
        p->data=x;
        if(head==NULL){
            head=p;
            tail=p;
        } 
        else{
            tail->next=p;
            p->prev=tail;
            tail=p;
        }
    }
    //读取关键字并输出前驱后驱内容
    int y;//万一y的值是一个链表中没有的值呢  那就没有输出
    struct node* cur=head;
    for(int i=0;i<m;i++){
        if(scanf("%d",&y)!=1){return 1;}
        for(cur=head;cur!=NULL;cur=cur->next){
            if(y==cur->data){
                   if(cur->prev!=NULL&&cur->next!=NULL){
                    printf("%d %d\n", cur->prev->data, cur->next->data);
                   }
                   else if(cur->prev!=NULL){
                    printf("%d\n", cur->prev->data);
                   }
                   else if(cur->next!=NULL){
                    printf("%d\n", cur->next->data);
                   } 
                   else {printf("\n");} 
                   break; 
                   }
            }
        }
   
    
    //释放内存  要分两个方向吗？不，好像不用？
    cur=head;
    while(cur!=NULL){
        struct node* next=cur->next;
        free(cur);
        cur=next;
    }
    return 0;
}