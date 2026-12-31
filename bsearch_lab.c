#include<stdio.h>
#include<stdlib.h>
//排序函数
int sort_rise(const void* a,const void* b){
    long long x=*(long long*)a;
    long long y=*(long long*)b;
    if(x<y){
        return -1;
    }
    else if(x>y){
        return 1;
    }
    else{
        return 0;
    }
}
//二分函数1 返回第一个>=x的下标
long long lower_bound(long long* a,long long n,long long x){
    long long left=0;
    long long right=n-1;
    long long ans=n;
    while(left<=right){
        long long mid=left+(right-left)/2;
        if(a[mid]>=x){
            ans=mid;
            right=mid-1;
        }
        else{
            left=mid+1;
        }
    }
    return ans;
}
//二分函数2  返回第一个>x的下标
long long upper_bound(long long* a,long long n,long long x){
    long long left=0;
    long long right=n-1;
    long long ans=n;
    while(left<=right){
        long long mid=left+(right-left)/2;
        if(a[mid]>x){
            ans=mid;
            right=mid-1;
        }
        else{
            left=mid+1;
        }   
    }
    return ans;
}
//切木头函数
long long wood(long long* a,long long n,long long max,long long k){
    long long ans=0;
    long long left=1;
    long long right=max;
    while(left<=right){
        long long num=0;
        long long mid=left+(right-left)/2;
        for(long long i=0;i<n;i++){
            num+=a[i]/mid;
        }
        if(num>=k){
            ans=mid;
            left=mid+1;
        }
        else {
           right=mid-1;
        }
    }
    
    return ans;
}
int main(void){
    long long n;//数组长度
    long long q;//查询次数
    long long k;//切出的最少段数
    if(scanf("%lld %lld %lld",&n,&q,&k)!=3||n<=0||q<0||k<=0){
        return 1;
    }
    //创建数组
    long long* a=(long long*)calloc(n,sizeof(long long));
    if(a==NULL){return 0;}
    for(long long i=0;i<n;i++){
        long long x;
        if(scanf("%lld",&x)!=1){return 1;}
        a[i]=x;
    }
    //数组排序 升序
    qsort(a,n,sizeof(long long),sort_rise);
    //查询开始
    for(long long i=0;i<q;i++){
        long long x;
        if(scanf("%lld",&x)!=1){return 1;}
        long long lb=lower_bound(a,n,x);
        long long ans1=lb;
        if(ans1==n){ans1=-1;}
        long long ub=upper_bound(a,n,x);
        long long ans2=ub-1;
        long long ans3=ub-lb;
        printf("%lld %lld %lld\n",ans1,ans2,ans3);
        
    }
    //part2:切木头
    //要切出至少k段等长木头,每段能切出的最大整数长度
    //首先确定长度范围
    long long max=a[0];
    for(long long i=0;i<n;i++){
        if(a[i]>max){max=a[i];}
    }
    long long ans4=wood(a,n,max,k);
    printf("%lld\n",ans4);
    free(a);
    return 0;  
}