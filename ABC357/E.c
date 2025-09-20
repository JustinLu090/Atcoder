//AC
#include <stdio.h>
#include <stdlib.h>

#define MAXN 200005
int N;
int a[MAXN];
int search_tag;
int visited_depth[MAXN];// record the depth of the node
int visited_tag[MAXN];
int ans[MAXN];

int check(int node, int depth){ //depth : the number of node from the start node to the current node
    if(visited_tag[node] == search_tag){ // we have visited the node in this traversal : there is a cycle
        int cycle_len = depth - visited_depth[node];
        ans[node] = cycle_len;
        int cur_node = a[node];
        //update the ans[node] for every node in the cycle
        while(cur_node != node){
            ans[cur_node] = cycle_len;
            cur_node = a[cur_node];
        }
    }
    else if(ans[node] > 0){ // we have checked the node
        return ans[node];
    }
    else{
        visited_tag[node] = search_tag;
        visited_depth[node] = depth;
        int value;
        value = check(a[node], depth+1);//move to next node
        if(ans[node] == 0){
            ans[node] = value + 1;
        } 
        return ans[node];
    }
}

int main() {
    scanf("%d", &N);
    long long result = 0;
    
    for (int i = 1; i <= N; i++) {
        scanf("%d", &a[i]);
    }
    
    for (int i = 1; i <= N; i++) {
        if(ans[i] == 0){ //the node i has not been checked
            search_tag++;
            check(i, 1);//initial depth = 1 (the node itself)
        }
        result += ans[i];
    }
    
    printf("%lld", result);
    return 0;
}