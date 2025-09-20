#include<string.h>
#include<stdio.h>

int main(){
    int n, t_len, a[100], len[100][10];
    char s[100][10][11], t[101];

    scanf("%s", t);
    t_len = strlen(t);
    scanf("%d", &n);
    for(int i=0;i<n;i++){
        scanf("%d", &a[i]);
        for(int j=0;j<a[i];j++){
            scanf("%s", s[i][j]);
            len[i][j] = strlen(s[i][j]);
        }
    }

    //c[i][j] refers to the expense of after conconcatenating strings in A_i 
    //(c[i][j], i refers to A_i, j refers to the length of current S)
    int c[101][101];
    c[0][0] = 0; //when the current length is 0, you should always conconcatenate the string in A_i.
    for(int i=1;i<=t_len;i++) c[0][i] = 2000;
    for(int i=0;i<n;i++){
        for(int j=0;j<=t_len;j++) c[i+1][j] = c[i][j];
        for(int j=0;j<a[i];j++){
            for(int k=0;k<t_len;k++){
                if(strncmp(&t[k], s[i][j], len[i][j]) == 0 && c[i+1][k+len[i][j]] > c[i][k]+1)
                    c[i+1][k+len[i][j]] = c[i][k]+1; 
                    //since we want the minimum cost, if the original value is larger, we replace it with c[i][k]+1
            }
        }
    }
    //after the loops, c[n][t_len] will be the answer, since we change c[i+1][...] every time in the loop
    if(c[n][t_len] == 2000) printf("-1");
    else{
        printf("%d\n",c[n][t_len]);
    }
    return 0;
}