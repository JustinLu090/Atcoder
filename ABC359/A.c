#include<stdio.h>
#include<string.h>
#define len 12

int main(){
    int N, count = 0;
    char str[len];
    scanf("%d", &N);
    for(int i=0;i<N;i++){
        scanf("%s", str);
        if(strcmp(str, "Takahashi") == 0)
            count++;
    }
    printf("%d", count);
    return 0;
}