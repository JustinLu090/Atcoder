//AC
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<limits.h>

#define MAXN 100000
#define MAXM 10
#define INF	0x3f3f3f3f

int Min(int a, int b){
    if(a < b) return a;
    else return b;
}

int main(){
    char S[MAXN][MAXM+1];
    int dp[MAXN], dq[MAXN];
    //dp:the minimum distance from city 1 to city i, dq: the minimum distance from city i to city N
    int N, M;
    scanf("%d%d", &N, &M);
    for(int i=0;i<N;i++){
        scanf("%s", S[i]);
    }
    memset(dp, 0x3f, N*sizeof *dp);//set every element in dp to INT_MAX
    dp[0] = 0;//the distance from city 1 to city 1 is 0
    for(int i = 0;i<N;i++){
        for(int j=i+1;j<=i+M && j < N;j++){
            if(S[i][j-i-1] == '1'){
                dp[j] = Min(dp[j], dp[i]+1);
            }
        }
    }
    memset(dq, 0x3f, N*sizeof *dq);
    dq[N-1] = 0;//the distance from city N to city N is 0
    for(int j = N-1;j>=0;j--){
        for(int i=j-1;i>=0 && j <= i+M;i--){ // if there is a path form i to j, check whether it makes dq[i] less or not 
            if(S[i][j-i-1] == '1'){
                dq[i] = Min(dq[i], dq[j]+1);
                //dq[j]+1 is the distance of the path: i -> j -> N
                //dq[i] is the distance of the path: i -> ...(not j) -> N
            }
        }
    }

    for(int k=1;k<N-1;k++){
        int d = INF;
        for(int i = k-1;i>=0 && i+M>=k;i--){//for the left side of k(from city 1 to i)
            //i+M:the farest city a teleport can reach from city i (i+M >= k means the teleport may pass k, so we do check below)
            for(int j=k+1;j<N && j<=i+M;j++){ //for the right side of k(from city j to N)
            //TODO:why j<=i+M
                if(S[i][j-i-1] == '1'){ //if we can teleport from city i to city j
                    d = Min(d, dp[i]+dq[j]+1);
                }
            }
        }
        if(d == INF) printf("-1 ");
        else printf("%d ", d);
    }
    return 0;

}