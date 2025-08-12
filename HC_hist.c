#include <stdio.h>
#include <stdlib.h>

#define MAX 20

// Function to perform Steepest-Ascent Hill Climbing with history
void hillClimbWithHistory(int graph[MAX][MAX], int h[MAX], int n, int start, int goal) {
    int current = start;
    int visited[MAX] = {0};
    int path[MAX];
    int pathLen = 0;

    visited[current] = 1;
    path[pathLen++] = current;

    while (1) {
        if (current == goal) { // Stop immediately if goal reached
            printf("\nGoal reached!\n");
            break;
        }

        int bestNeighbor = -1;
        int bestH = 9999;

        // Find the best neighbor with lowest heuristic
        for (int i = 0; i < n; i++) {
            if (graph[current][i] == 1 && !visited[i]) { // connected and not visited
                if (h[i] < bestH) {
                    bestH = h[i];
                    bestNeighbor = i;
                }
            }
        }

        // If no better neighbor found, stop
        if (bestNeighbor == -1 || h[bestNeighbor] >= h[current]) {
            printf("\nNo better neighbor found. Search stopped.\n");
            break;
        }

        // Move to the best neighbor
        current = bestNeighbor;
        visited[current] = 1;
        path[pathLen++] = current;
    }

    // Print the search history
    printf("\nPath History: ");
    for (int i = 0; i < pathLen; i++) {
        printf("%d", path[i]);
        if (i < pathLen - 1) printf(" -> ");
    }
    printf("\n");
}

int main() {
    int n = 6; // number of vertices
    int graph[MAX][MAX] = {
        {0,1,1,0,0,0},
        {1,0,1,1,0,0},
        {1,1,0,0,1,0},
        {0,1,0,0,1,1},
        {0,0,1,1,0,1},
        {0,0,0,1,1,0}
    };

    // Lower heuristic means closer to goal
    int h[MAX] = {5, 4, 3, 2, 1, 0};

    int start = 0;
    int goal = 5;

    hillClimbWithHistory(graph, h, n, start, goal);

    return 0;
}
