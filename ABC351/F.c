#include <stdio.h>
#include <stdlib.h>
#define ll long long

int cmp(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void update(int idx, int val, ll *fenwick, int N) {
    while (idx <= N) {
        fenwick[idx] += val;
        idx += idx & -idx;
    }
}

ll query(int idx, ll *fenwick) {
    ll sum = 0;
    while (idx > 0) {
        sum += fenwick[idx];
        idx -= idx & -idx;
    }
    return sum;
};

int lower_bound(int* array, int size, int value) {
    int left = 1;
    int right = size;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (array[mid] < value) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}


int main() {
    int N;
    scanf("%d", &N);
    
    int *A = (int *)malloc((N+1) * sizeof(int));
    int *sorted_A = (int *)malloc((N+1) * sizeof(int));
    for (int i = 1; i <= N; i++) {
        scanf("%d", &A[i]);
        sorted_A[i] = A[i];
    }

    qsort(sorted_A+1, N, sizeof(int), cmp);

    ll *fenwick = (ll *)calloc(N + 1, sizeof(ll));

    int *index = (int *)malloc((N+1) * sizeof(int));
    for (int i = 1; i <= N; i++) {
        index[i] = lower_bound(sorted_A, N, A[i]);
        //printf("A:%d index:%d\n", A[i], index[i]);
    }

    ll result = 0;
    for (int i = N ; i >= 1; i--) {
        result += (query(N, fenwick) - query(index[i], fenwick));
        update(index[i], A[i], fenwick, N);
        printf("result:%d\n", result);
    }

    printf("%lld\n", result);

    free(A);
    free(sorted_A);
    free(fenwick);
    free(index);
    return 0;
}
