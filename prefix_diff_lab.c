#include<stdio.h>
#include<stdlib.h>
int main(){
    //first,读入数组长度n并读入n个初始整数
    long long n;
    if(scanf("%lld",&n)!=1||n<=0){return 1;}
    long long m;//区间修改次数
    if(scanf("%lld",&m)!=1||m<0){return 1;}
    long long q;//区间查询次数
    if(scanf("%lld",&q)!=1||q<0){
        return 1;
    }
    long long* p=(long long *)calloc(n+2,sizeof(long long));
    for(long long i=1;i<=n;i++){//下标从1开始
        long long x;
        if(scanf("%lld",&x)!=1){return 1;}
        *(p+i)=x;
    }
    //定义差分数组
    long long* D=(long long *)calloc(n+2,sizeof(long long));
    for(long long i=1;i<=n;i++){
        D[i]=p[i]-p[i-1];
    }
    for(long long i=1;i<=m;i++){
        long long L,R,V;
        if(scanf("%lld %lld %lld",&L,&R,&V)!=3||L<1||R>n||L>R){
            return 1;
        }
        D[L]+=V;
        D[R+1]-=V;    
    }
    //对差分数组求前缀和，得到还原数组
    for(long long i=1;i<=n;i++){
        p[i]=p[i-1]+D[i];
    }
    //求原数组前缀和
    long long* A=(long long*)calloc(n+2,sizeof(long long));
    for(long long i=1;i<=n;i++){
        A[i]=A[i-1]+p[i];
    }
    
    for(long long i=0;i<q;i++){
        long long l,r;
        if(scanf("%lld %lld",&l,&r)!=2||l<1||r>n||l>r){
            return 1;
        }
        printf("%lld\n",A[r]-A[l-1]);
    }
    free(p);
    free(D);
    free(A);
    return 0;
}