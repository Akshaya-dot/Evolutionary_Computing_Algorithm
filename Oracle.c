#include <stdio.h>

#define MAX 10

void oracleSearch(int graph[MAX][MAX], int oracleDist[], int n, int start, int goal) {
    int visited[MAX] = {0};
    int current = start;

    printf("Path: %d", current);
    visited[current] = 1;

    while (current != goal) {
        int nextNode = -1;
        int bestDist = oracleDist[current];

        // Pick neighbor that reduces oracle distance
        for (int i = 0; i < n; i++) {
            if (graph[current][i] && !visited[i]) {
                if (oracleDist[i] < bestDist) {
                    bestDist = oracleDist[i];
                    nextNode = i;
                }
            }
        }

        if (nextNode == -1) {
            printf("\nNo step reduces distance. Stopping.\n");
            return;
        }

        current = nextNode;
        visited[current] = 1;
        printf(" -> %d", current);
    }

    printf("\nGoal reached optimally!\n");
}

int main() {
    int n = 5; // number of vertices
    int graph[MAX][MAX] = {0};
    int oracleDist[MAX];
    int start = 0;
    int goal = 4;

    // Predefined edges
    int edges[][2] = {
        {0, 1},
        {0, 2},
        {1, 3},
        {2, 3},
        {2, 4},
        {3, 4}
    };
    int numEdges = sizeof(edges) / sizeof(edges[0]);

    // Build graph
    for (int i = 0; i < numEdges; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        graph[u][v] = 1;
        graph[v][u] = 1; // undirected
    }

    // Predefined oracle distances to goal
    int predefinedOracle[] = {3, 2, 1, 1, 0};
    for (int i = 0; i < n; i++) {
        oracleDist[i] = predefinedOracle[i];
    }

    oracleSearch(graph, oracleDist, n, start, goal);

    return 0;
}
