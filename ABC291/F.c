#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

#define MAXN 100000
#define MAXM 10

typedef struct Node {
    int v;
    struct Node* next;
} Node;

int N, M;
char S[MAXN+1][MAXM + 1];
Node* adjList[MAXN+1];
int shortest_dist[MAXN+1]; //the shortest distance from city 1 to city i
int queue[MAXN+1];

void addEdge(int u, int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->v = v;
    newNode->next = adjList[u];
    adjList[u] = newNode;
}

void bfs(int exclude){
    for(int i=1;i<=N;i++){
        shortest_dist[i] = INT_MAX;
    }

    int head = 1, tail = 1;
    queue[tail] = 1;
    tail++;
    shortest_dist[1] = 0;

    while(head < tail){
        int u = queue[head]; //pop 
        head++;
        Node* node = adjList[u];
        while(node != NULL){
            int v = node->v;
            if(v == exclude){
                node = node->next;
                continue;
            }
            if(shortest_dist[v] == INT_MAX) { //v is not visited
                shortest_dist[v] = shortest_dist[u] + 1;
                queue[tail] = v;
                tail++;
            }
            node = node->next;
        }
    }

}


int main(){
    scanf("%d%d", &N, &M);
    for(int i=1;i<=N;i++){
        scanf("%s", S[i]);
        adjList[i] = NULL;
    }

    for(int i=1;i<=N;i++){
        for(int j=i+1;j<=M+i;j++){
            if(S[i][j-i-1] == '1'){
                //printf("add %d to %d\n", i, j);
                addEdge(i, j);
            }
        }
    }

    for(int k=2;k<=N-1;k++){
        bfs(k);
        if(shortest_dist[N] == INT_MAX){
            printf("-1 ");
        }
        else{
            printf("%d ", shortest_dist[N]);
        }
    }

    // 釋放記憶體
    for (int i = 0; i < N; i++) {
        Node* node = adjList[i];
        while (node != NULL) {
            Node* temp = node;
            node = node->next;
            free(temp);
        }
    }
    return 0;
}