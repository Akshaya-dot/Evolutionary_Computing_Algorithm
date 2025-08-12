#include <stdio.h>

#define MAX 20

int found = 0;
int parent[MAX];

void dfs_limited(int adj[MAX][MAX], int visited[MAX], int u, int goal, int depth, int limit, int n) {
    if (found) return;
    visited[u] = 1;
    if (u == goal) {
        found = 1;
        return;
    }
    if (depth >= limit) return;

    for (int v = 0; v < n; v++) {
        if (adj[u][v] && !visited[v]) {
            parent[v] = u;
            dfs_limited(adj, visited, v, goal, depth + 1, limit, n);
        }
    }
}

void print_path(int start, int goal) {
    int path[MAX], len = 0;
    for (int v = goal; v != -1; v = parent[v]) {
        path[len++] = v;
    }
    for (int i = len - 1; i >= 0; i--) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

int main() {
    int n = 6;  // number of vertices
    int e = 6;  // number of edges

    int adj[MAX][MAX] = {0};

    // predefined edges
    int edges[6][2] = {
        {0, 1},
        {0, 2},
        {1, 3},
        {1, 4},
        {2, 5},
        {3, 5}
    };

    for (int i = 0; i < e; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u][v] = adj[v][u] = 1;
    }

    int start = 0;
    int goal = 5;

    for (int i = 0; i < MAX; i++) parent[i] = -1;

    for (int limit = 0; limit < n; limit++) {
        int visited[MAX] = {0};
        found = 0;
        dfs_limited(adj, visited, start, goal, 0, limit, n);

        if (found) {
            printf("Goal %d found at depth %d\n", goal, limit);
            printf("Path: ");
            print_path(start, goal);
            return 0;
        }
    }

    printf("Goal not reachable.\n");
    return 0;
}
