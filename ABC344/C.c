#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include<stdbool.h>
#define SIZE 101
#define X_SIZE 200005

int main(){
    int n, m, l, q;
    scanf("%d", &n);
    int a[SIZE];
    for(int i=0;i<n;i++) scanf("%d", &a[i]);
    scanf("%d", &m);
    int b[SIZE];
    for(int i=0;i<m;i++) scanf("%d", &b[i]);
    scanf("%d", &l);
    int c[SIZE];
    for(int i=0;i<l;i++) scanf("%d", &c[i]);
    scanf("%d", &q);
    int x[X_SIZE];
    for(int i=0;i<q;i++) scanf("%d", &x[i]);

    static char S[310000000] = {0};
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            for(int k=0;k<l;k++){
                S[a[i]+b[j]+c[k]]++;
            }
        }
    }

    for (int i=0; i<q; i++) {
        if (S[x[i]]>0) {
            printf("Yes\n");
        } else {
            printf("No\n");
        }
    }        
    return 0;
}