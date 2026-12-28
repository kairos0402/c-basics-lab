#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct task{
    char name[32];
    int time_cost;
    int score;
};
//比较函数
int cmp_task(const void* a,const void* b){
    const struct task* A=(const struct task*)a;
    const struct task* B=(const struct task*)b;
    if(A->time_cost>B->time_cost){
        return 1; 
    }
    else if(A->time_cost<B->time_cost){
        return -1;
    }
    else{
        if(A->score>B->score){
            return -1;
        }
        else if(A->score<B->score){
            return 1;
        }
        else {
            return strcmp(A->name,B->name);
        }
    } 
      
}
int main(void){
    int n,t;
    if(scanf("%d %d",&n,&t)!=2||n<=0||t<0){
        return 1;
    }
    //读入n个任务
    struct task* p=(struct task*)malloc(n*sizeof(struct task));
    if(p==NULL){return 1;}
    for(int i=0;i<n;i++){
        char name[32];
        scanf("%31s",name);
        strcpy((p+i)->name,name);
        scanf("%d",&((p+i)->time_cost));
        scanf("%d",&((p+i)->score));
    }
    //qsort使用模板:qsort(数组名，元素个数，每个元素的大小，比较函数名);
    qsort(p,n,sizeof(struct task),cmp_task);
    //计算总时间t内最多能完成的任务数，总分数
    int sum_time=0;
    int count=0;
    int sum_score=0;
    for(int i=0;i<n;i++){
        sum_time+=(p+i)->time_cost;
        if(sum_time>t){break;}
        count++;
        sum_score+=(p+i)->score;
    }
    printf("已完成的任务数为%d\n",count);
    printf("已完成任务数的总分数为%d\n",sum_score);
    for(int i=0;i<count;i++){
        printf("%s\n",(p+i)->name);   
    }
    //释放内存
    free(p);
    return 0;
}