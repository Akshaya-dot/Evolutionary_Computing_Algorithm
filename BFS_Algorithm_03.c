#include <stdio.h>

#define MAX_N 10
#define EMPTY  -1

int q[MAX_N];
int q_front = EMPTY, q_back = EMPTY;

void q_push(int x) {
    if (q_front == EMPTY) q_front = 0;
    q_back++;
    q[q_back] = x;
}

int q_pop() {
    if (q_front == EMPTY) return EMPTY;
    int v = q[q_front++];
    if (q_front > q_back) q_front = q_back = EMPTY;
    return v;
}

int q_is_empty() {
    return q_front == EMPTY;
}

// BFS that stops when goal is found
void bfs_matrix(int n, int adj[MAX_N][MAX_N], int start, int goal) {
    int visited[MAX_N] = {0};
    int parent[MAX_N];
    for (int i = 0; i < n; i++) parent[i] = -1;

    q_front = q_back = EMPTY;
    visited[start] = 1;
    q_push(start);

    printf("BFS order: ");
    while (!q_is_empty()) {
        int u = q_pop();
        printf("%d ", u);

        if (u == goal) {  // Stop when goal reached
            printf("\nGoal %d found!\n", goal);

            // Print path
            printf("Path: ");
            int path[MAX_N], len = 0;
            for (int v = goal; v != -1; v = parent[v])
                path[len++] = v;
            for (int i = len - 1; i >= 0; i--)
                printf("%d ", path[i]);
            printf("\n");
            return;
        }

        for (int v = 0; v < n; v++) {
            if (adj[u][v] && !visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                q_push(v);
            }
        }
    }
    printf("\nGoal %d not found.\n", goal);
}

int main() {
    int n = 6;
    int adj[MAX_N][MAX_N] = {0};

    adj[0][1] = adj[1][0] = 1;
    adj[0][2] = adj[2][0] = 1;
    adj[1][3] = adj[3][1] = 1;
    adj[1][5] = adj[5][1] = 1;
    adj[2][4] = adj[4][2] = 1;

    bfs_matrix(n, adj, 0, 5); // BFS from 0 to goal 4
    return 0;
}

