#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int graph[MAX][MAX];
int visited[MAX];
int deadEnd[MAX];
int vertices;

int dfs_with_history(int current, int goal) {
    if (current == goal) {
        printf("%d ", current);
        return 1;
    }

    visited[current] = 1;

    for (int i = 0; i < vertices; i++) {
        if (graph[current][i] == 1 && !visited[i] && !deadEnd[i]) {
            if (dfs_with_history(i, goal)) {
                printf("%d ", current);
                return 1;
            }
        }
    }

    deadEnd[current] = 1;
    visited[current] = 0;
    return 0;
}

int main() {
    // Predefined number of vertices and edges
    vertices = 5;
    int edges = 6;

    // Predefined edges (undirected graph)
    int predefinedEdges[6][2] = {
        {0, 1},
        {0, 2},
        {1, 3},
        {2, 3},
        {3, 4},
        {1, 2}
    };

    // Predefined start and goal
    int start = 0;
    int goal = 4;

    // Initialize adjacency matrix
    for (int i = 0; i < vertices; i++)
        for (int j = 0; j < vertices; j++)
            graph[i][j] = 0;

    // Fill graph from predefined edges
    for (int i = 0; i < edges; i++) {
        int u = predefinedEdges[i][0];
        int v = predefinedEdges[i][1];
        graph[u][v] = 1;
        graph[v][u] = 1; // because undirected
    }

    // Run DFS with history
    printf("DFS with history (avoiding dead-ends):\n");
    if (!dfs_with_history(start, goal)) {
        printf("No path found.\n");
    } else {
        printf("\n");
    }

    return 0;
}
