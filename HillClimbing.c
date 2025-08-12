#include <stdio.h>

#define MAX 10

// Simple Hill Climbing Algorithm
void hillClimb(int graph[MAX][MAX], int h[], int start, int goal, int n) {
    int current = start;
    printf("Path: %d", current);

    while (current != goal) {
        int foundBetter = 0;

        for (int i = 0; i < n; i++) {
            if (graph[current][i] == 1 && h[i] < h[current]) { 
                // Move to the first better neighbor
                current = i;
                printf(" -> %d", current);
                foundBetter = 1;
                break; 
            }
        }

        if (!foundBetter) {
            printf("\nNo better neighbor found. Stopping.\n");
            break;
        }
    }

    if (current == goal) {
        printf("\nReached Goal %d!\n", goal);
    }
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
    int goal = 4;

    hillClimb(graph, h, start, goal, n);

    return 0;
}
