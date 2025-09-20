#include <stdio.h>

long long popcount(long long x) {
    long long count = 0;
    while (x) {
        count += x & 1;
        x >>= 1;
    }
    return count;
}

long long sum_popcounts(long long N, long long M) {
    const long long MOD = 998244353;
    long long total_sum = 0;
    
    for (long long k = 0; k <= N; ++k) {
        total_sum = (total_sum + popcount(k & M)) % MOD;
        printf("%lld\n", total_sum);
    }
    
    return total_sum;
}

int main() {
    long long N, M;
    scanf("%lld%lld", &N, &M);
    
    long long result = sum_popcounts(N, M);
    printf("%lld\n", result);
    return 0;
}