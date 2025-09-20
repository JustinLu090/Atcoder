//WA
#include<stdio.h>
#include<stdlib.h>
#define LL long long
#define MAXN 200005

LL A[MAXN], B[MAXN];
int X[MAXN];
LL stage_time[MAXN] = {0}; // record the finish time of the stage i

int main(){
    int N;
    scanf("%d", &N);
    stage_time[1] = 0;
    for(int i=1;i<=N-1;i++){
        scanf("%lld%lld%d", &A[i], &B[i], &X[i]);
        stage_time[i+1] = stage_time[i] + A[i];
    }

    for(int i=1;i<=N-1;i++){
        int temp = i;
        while(stage_time[i] + B[i] < stage_time[X[i]]){
            stage_time[X[i]] = stage_time[i] + B[i];
            i = X[i];
        }
        i = temp;
    }
    printf("%lld", stage_time[N]);
    return 0;
}
