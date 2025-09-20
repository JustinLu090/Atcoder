//dp
using namespace std;
#include <iostream>
#include<limits.h>
#include<algorithm>
#include <functional>
#define ll long long
ll f[100001];

int main(){
    int N;
    int color = 1;
    cin >> N;
    cin >> f[color];
    for(int i=2;i<=N;i++) {
        ll a;
        cin >> a;
        if(a <= f[color]){ // add a new color
            color++;
            f[color] = a;
        }
        else{
            *upper_bound(f+1,f+color+1,a, greater<int>()) = a;
            //return the first element that > a in the interval f[1] ~ f[color]
            //greater<int>() : descending order
        }
    }
    cout << color << endl;
    return 0;
}