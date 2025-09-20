#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <limits>

using namespace std;
#define LL long long
#define MAXN 101
#define MAXK 6
#define MAXP 6
#define INF 2e12

int N, K, P;
LL cost[MAXN];
int A[MAXN][MAXK];
LL dp[MAXP][MAXP][MAXP][MAXP][MAXP]; 
int aim[MAXK] = {0};

LL min(LL a, LL b) {
    if(a <= b) return a;
    else return b;
}

int main() {
    cin >> N >> K >> P;
    
    for (int i = 1; i <= N; i++) {
        cin >> cost[i];
        for (int j = 1; j <= K; j++) {
            cin >> A[i][j];
        }
    }
    
    for (int a = 0; a < MAXP; a++) {
        for (int b = 0; b < MAXP; b++) {
            for (int c = 0; c < MAXP; c++) {
                for (int d = 0; d < MAXP; d++) {
                    for (int e = 0; e < MAXP; e++) {
                        dp[a][b][c][d][e] = INF;
                    }
                }
            }
        }
    }

    for(int i=1;i<=K;i++) aim[i] = P;

    dp[0][0][0][0][0] = 0;
    //dp[na][nb][nc][nd][ne] records the cost when the value of those parameters reach na, nb, nc, nd, ne respectively.
    for (int i = 1; i <= N; i++) {
        for (int a = aim[1]; a >= 0; a--) {
            for (int b = aim[2]; b >= 0; b--) {
                for (int c = aim[3]; c >= 0; c--) {
                    for (int d = aim[4]; d >= 0; d--) {
                        for (int e = aim[5]; e >= 0; e--) {
                            int na = min(a + A[i][1], aim[1]);
                            int nb = min(b + A[i][2], aim[2]);
                            int nc = min(c + A[i][3], aim[3]);
                            int nd = min(d + A[i][4], aim[4]);
                            int ne = min(e + A[i][5], aim[5]);
                            dp[na][nb][nc][nd][ne] = min(dp[na][nb][nc][nd][ne], dp[a][b][c][d][e] + cost[i]);
                        }
                    }
                }
            }
        }
    }
    
    if (dp[aim[1]][aim[2]][aim[3]][aim[4]][aim[5]] == INF) {
        cout << "-1" << endl;
    } else {
        cout << dp[aim[1]][aim[2]][aim[3]][aim[4]][aim[5]] << endl;
    }
    return 0;
}