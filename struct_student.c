#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct student{
    char name[32];
    int score;
};
void sort(struct student *p,int n){
    //对成绩高低进行排序
    for(int i = 0;i < n-1;i++){
        for(int j = 0;j < n-i-1;j++){
            if(((p+j)->score) < ((p+j+1)->score) || (((p+j)->score) == ((p+j+1)->score)&&(strcmp((p+j)->name,(p+j+1)->name) > 0))){
                struct student temp = p[j];
                p[j] = p[j+1];
                p[j+1] = temp;
            }
        }
    }
    return ;
}
int main(void){
    int n;
    scanf("%d",&n);
    if(scanf("%d",&n) != 1&&n <= 0){
        return 1;}
    struct student *p = malloc(n*sizeof(struct student));
    if(p==NULL){return 1;}
    for(int i = 0; i < n;i++){
        scanf("%31s",((p+i)->name));
        scanf("%d",&((p+i)->score));
        if (scanf("%31s %d", (p + i)->name, &(p + i)->score) != 2){free(p);return 1;}
    }
    sort(p,n);
    //输出
    for(int i = 0;i < n;i++){
        printf("%s %d\n",(p+i)->name,(p+i)->score);
    }
    free(p);
    p = NULL;
    return 0;


}
