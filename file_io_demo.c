#include<stdio.h>
//文件，试试看吧
int main(void){
    FILE* fp;//只有通过文件指针变量才能调用相应的文件
    fp=fopen("student.txt","w");//用fp指针打开文件并进入写入模式
    if(fp==NULL){
        perror("can't open the file");
        return 1;
    }
    fprintf(fp,"tom 34\n");
    fprintf(fp,"eric 45\n");
    fprintf(fp,"ian 77\n");
    fclose(fp);//关闭文件
    fp=fopen("student.txt","r");
    if(fp==NULL){
        perror("can't open the file");
        return 1;
    }
    //fscanf用于从文件中按格式读取数据，与scanf很想，只是数据来源是文件而非键盘
    char name[105];
    int score;
    while(fscanf(fp,"%104s %d",name,&score)==2){
        printf("%s %d\n",name,score);
    }
    fclose(fp);
    return 0;
}