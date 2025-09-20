//AC
#include <stdio.h>
#include <stdlib.h>
#define MAXN 200000

int N, M;

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

Node* adj[MAXN + 1];
int in_degree[MAXN + 1];
int queue[MAXN + 1];

void add_edge(int u, int v) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = v;
    newNode->next = adj[u];
    adj[u] = newNode;
    in_degree[v]++;
}

int topological_sort(int* result) {
    int front = 0, rear = 0;
    for (int i = 1; i <= N; i++) {
        if (in_degree[i] == 0) {
            queue[rear] = i;
            rear++;
        }
    }
    int count = 1;
    while (front < rear) {
        if (rear - front > 1) return 0; // More than one way to proceed
        int node = queue[front];
        front++;
        result[count] = node;
        count++;
        Node* temp = adj[node];
        while (temp) {
            int neighbor = temp->vertex;
            if (--in_degree[neighbor] == 0) {
                queue[rear] = neighbor;
                rear++;
            }
            temp = temp->next;
        }
    }
    //printf("C:%d\n", count);
    return count == (N+1);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < M; i++) {
        int X, Y;
        scanf("%d %d", &X, &Y);
        add_edge(X, Y);
    }
    
    int result[MAXN+1];
    int ans[MAXN+1];
    if (topological_sort(result)) {
        printf("Yes\n");
        for (int i = 1; i <= N; i++) {
            ans[result[i]] = i;
        }
        for(int i=1;i<=N;i++){
            printf("%d ", ans[i]);
        }
        printf("\n");
    } else {
        printf("No\n");
    }
    
    return 0;
}