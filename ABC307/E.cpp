using namespace std;
#include<stdio.h>
#include<stdlib.h>
#include <iostream>
#include<vector>
#define ll long long

ll n,m;
const int mod=998244353;

int main(){
    cin >> n >> m;
    vector<vector<ll>> dp(n+1, vector<ll>(2, 0));
    //dp[i][0] refers to the i-th number is same as the first number
    dp[1][0] = 1; 
    for(int i=1;i<=n-2;i++){
        dp[i+1][0] += dp[i][1];

        dp[i+1][0] %= mod;

        dp[i+1][1] += dp[i][0] * (m-1) % mod;
        dp[i+1][1] %= mod;
        dp[i+1][1] += dp[i][1] * (m-2);
        dp[i+1][1] %= mod;
    }

    //the n-th number should be different from the first number
    dp[n][1] += dp[n-1][0] * (m-1) % mod;
    dp[n][1] += dp[n-1][1] * (m-2) % mod;
    dp[n][1] %= mod;
    ll ans = dp[n][1];
    ans *= m;// the first number has m choices
    ans %= mod;
    cout << ans << endl;
    return 0;
}