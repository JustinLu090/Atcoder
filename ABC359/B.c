#include<stdio.h>

int main(){
    int N;
    scanf("%d", &N);
    int ans = 0, count = 1;
    int A[205];
    for(int i=0;i<2*N;i++,count++){
        scanf("%d", &A[i]);
        if(count == 3){
            if(A[i-2] == A[i]) ans++;
            count--;
        }
    }
    printf("%d", ans);
    return 0;
}