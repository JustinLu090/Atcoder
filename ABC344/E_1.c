#include <stdio.h>
#include <stdlib.h>

#define HASHVAL 956437

typedef struct list {
    long long val;
    struct list *next; // for hash table
    struct list *left; // for doubly linked list
    struct list *right; // for doubly linked list
} List;

int hash_f(long long x) {
    return x % HASHVAL;
}

void insert(List *list, long long x, long long y) { //insert y after x
    int index_hash = hash_f(y);
    List *cur = &list[index_hash];
    while (cur->next != NULL && cur->val != y) cur = cur->next;
    if (cur->next == NULL) {
        cur->val = y;
        cur->next = malloc(sizeof(List));
    }
    index_hash = hash_f(x);
    List *q = &list[index_hash];
    while (q->val != x) q = q->next;
    q->right->left = cur;
    cur->right = q->right;
    cur->left = q;
    q->right = cur;
}

void delete(List *list, long long x) { //delete x from the list
    int index_hash = hash_f(x);
    List *q = &list[index_hash];
    while (q->val != x) q = q->next;
    q->left->right = q->right;
    q->right->left = q->left;
    q->left = NULL;
    q->right = NULL;
}

int main(void) {
    int n;
    scanf("%d", &n);
    
    int index_hash; 
    long long a;
    List *list = malloc(sizeof(List) * HASHVAL);
    scanf("%lld", &a);
    index_hash = hash_f(a);
    list[index_hash].val = a;
    list[index_hash].next = malloc(sizeof(List));
    list[index_hash].left = malloc(sizeof(List));
    list[index_hash].left->val = 0;
    list[index_hash].left->right = &list[index_hash];
    
    List *p, *q, *head;
    head = list[index_hash].left;
    p = &list[index_hash];
    if (n == 1) q = p;
    for (int i = 0; i < n - 1; i++) {
        scanf("%lld", &a);
        index_hash = hash_f(a);
        q = &list[index_hash];
        while (q->next != NULL) q = q->next;
        q->val = a;
        q->next = malloc(sizeof(List));
        p->right = q;
        q->left = p;
        p = q;
    }
    q->right = malloc(sizeof(List));
    q->right->val = 0;
    q->right->left = q;
    
    int Q;
    scanf("%d", &Q);
    int num;
    long long x, y;
    for (int i = 0; i < Q; i++) {
        scanf("%d", &num);
        if (num == 1) {
          // insert
          scanf("%lld%lld", &x, &y);
          insert(list, x, y);
        } else {
          // delete
          scanf("%lld", &x);
          delete(list, x);
        }
    }
    p = head->right;
    while (p->val != 0) {
        printf("%lld ", p->val);
        p = p->right;
    }
    return 0;
}