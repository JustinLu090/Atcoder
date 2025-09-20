#include <stdio.h>
#include <stdlib.h>

long long seg[810000]; //儲存各區間的增加量
int len=1;
long long A[410000];
int B[410000];

// node_l, node_r 指當前搜尋到的點代表之區間
// k是線段樹中該點的編號
//將區間 [ql, qr) 內的所有元素增加 x
void RangeAdd(int ql, int qr, int node_l, int node_r, int k, int x){ 
    if(qr<=node_l || node_r<=ql) return;
    if(ql<=node_l && node_r<=qr) seg[k]+=x;
    else {
        RangeAdd(ql ,qr, node_l, (node_l+node_r)/2, 2*k+1, x);
        RangeAdd(ql, qr, (node_l+node_r)/2, node_r, 2*k+2, x);
    }
}


// 查詢並用線段樹中紀錄的數值更新A[i]的值
long long searchA(long long *A, int i, int node_l, int node_r, int k, long long x){
    if(i+1<=node_l || node_r<=i) return 0;
    if(node_l==i && i+1==node_r) { //找到那個node
        long long temp=x+seg[k];
        A[i]+=temp;
        seg[k]-=temp;
        return A[i];
    }
    else { //當前的區間如果部分包含i，就去找其左右子樹(找更小的範圍區間)
        if(node_l<=i && i<(node_l+node_r)/2) return searchA(A, i, node_l, (node_l+node_r)/2, 2*k+1, x+seg[k]);//左子樹
        else return searchA(A, i, (node_l+node_r)/2, node_r, 2*k+2, x+seg[k]);//右子樹
    }
}


int main(){
    int N, M;
    scanf("%d%d", &N, &M);

    for(int i=0; i<N; i++) 
        scanf("%lld", &A[i]);
    for(int i=0; i<M; i++) 
        scanf("%d", &B[i]);

    //初始化線段樹
    while(len<2*N) len*=2;
    len--;
    for(int i=0; i<len; i++) seg[i]=0;

    long long ball_taken;
    for(int i=0; i<M; i++){
        ball_taken = searchA(A, B[i], 0, len/2+1, 0, 0);//將A[B[i]]中的球取出存入ball_taken
        //printf("Ball:%d\n", ball_taken);
        seg[0] += ball_taken/N;//整除的直接平均放入每個箱子

        //分配無法均分的餘數部分
        if(B[i]+1==N){ //B[i]是最後一個箱子
            RangeAdd(0, ball_taken%N, 0, len/2+1, 0, 1);//分給第0~(ball_taken%N)-1個箱子
        }
        else if(N < B[i]+1+ (A[B[i]]%N) ){ // (A[B[i]]%N) 為多出來要做分配的球數
            RangeAdd(B[i]+1, N, 0, len/2+1, 0, 1); //分配給[B[i]+1, N)區間內的箱子
            RangeAdd(0, A[B[i]]%N-(N-B[i]-1), 0, len/2+1, 0, 1);
        }
        else{ //不會碰到第N個箱子這個邊界:直接從B[i]下一個開始分配
            RangeAdd(B[i]+1, B[i]+1+A[B[i]]%N, 0, len/2+1, 0, 1);
        }
        A[B[i]]=0;
    }

    for(int i=0; i<N; i++) printf("%lld ", searchA(A, i, 0, len/2+1, 0, 0)); 
    return 0;
}