#include<stdio.h>
#include<string.h>
#include<stdlib.h>
struct node{
    char name[105];
    int score;
    struct node* next;
};
//函数:把文件内容读取到链表里
struct node* load_data(char* filename){
    FILE* fp=fopen(filename,"r");
    if(fp==NULL){
        return NULL;
    }
    char name[105];
    int score;  
    struct node* head=NULL;
    struct node* tail=NULL;
    while(fscanf(fp,"%104s %d",name,&score)==2){
        struct node* p=(struct node*)malloc(sizeof(struct node));
        if(p==NULL){fclose(fp); return head;}
        p->next=NULL;
        p->score=score;
        strcpy(p->name,name);
        if(head==NULL){
            head=p;
            tail=p;
        }
        else{
            tail->next=p;
            tail=p;
        }
    }
    fclose(fp);
    return head;
}
//函数1:追加学生数据函数
struct node* add(struct node* a){
    char name[105];
    int score;
    if(scanf("%104s %d",name,&score)!=2||score<0){
        return a;
    }
    struct node* m=(struct node*)malloc(sizeof(struct node));
    if(m==NULL){return a;}
    m->score=score;
    strcpy(m->name,name);
    m->next=a;
    a=m;
    return a;
}
//函数2:查看全部学生函数并找出分数最大值与平均值
void see(struct node* a){
    if(a==NULL){
        printf("暂无学生记录\n");
        return ;
    }
    struct node* cur=a;
    int sum=0;
    int count=0;
    int max=0;
    while(cur!=NULL){
        sum+=cur->score;
        count++;
        if(max<cur->score){
            max=cur->score;
        }
        printf("%s %d\n",cur->name,cur->score);
        cur=cur->next;   
    }
    printf("最高分为%d\n",max);
    printf("平均分为%.2f\n",(double)sum/count);
    return ;
}
//按姓名查找成绩
void find(struct node* a){
    char m[105];
    if(scanf("%104s",m)!=1){
        return ;
    }
    struct node* cur=a;
    int flag=0;
    while(cur!=NULL){
        if(strcmp(m,cur->name)==0){
            printf("%d\n",cur->score);
            flag=1;
            return ;
        }
        cur=cur->next;
    }
    if(flag==0){
        printf("查无此人\n");
        return ;
    }
}
//按姓名删除学生
struct node* del(struct node* a){
    char m[105];
    if(scanf("%104s",m)!=1){
        return a;
    }
    if(a==NULL){return NULL;}
    struct node* cur=a;
    struct node* cur1=cur->next;
    if(strcmp(a->name,m)==0){
            struct node* next=a->next;
            free(a);
            return next;
        }
    while(cur->next!=NULL){
        if(strcmp(cur1->name,m)==0){
            cur->next=cur1->next;
            free(cur1);
            return a;
        }
        cur=cur->next;
        cur1=cur->next;
    }
    printf("查无此人\n");
    return a;
}
//保存并推出
void save_file(struct node* a,char* filename){
    FILE* fp=fopen(filename,"w");
    if(fp==NULL){return ;}
    struct node* cur=a;
    while(cur!=NULL){
        fprintf(fp, "%s %d\n", cur->name, cur->score);
        cur=cur->next;
    }
    fclose(fp);
    cur=a;//释放链表
    while(cur!=NULL){
        struct node* next=cur->next;
        free(cur);
        cur=next;
    }

    return ;
}
int main(void){
    struct node* head=load_data("student.txt");
    int x;
    printf("\n1.新增 2.查看 3.查找 4.删除 0.保存退出: ");
    while(1){
        if(scanf("%d",&x)!=1){
            free(head);
            return 1;
        }
        switch(x){
            case 1:
              head=add(head);
              break;
            case 2:
              see(head);
              break;
            case 3:
              find(head);
              break;
            case 4:
              head=del(head);
              break;
            case 0:
              save_file(head,"student.txt");
              return 0;
              
        }

    }
}