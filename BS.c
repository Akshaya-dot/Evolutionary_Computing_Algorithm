#include <stdio.h>

#define MAX 10
#define BEAM_WIDTH 2

typedef struct {
    int node;
    int heuristic;
} Node;

void beamSearch(int graph[MAX][MAX], int h[], int start, int goal, int n) {
    Node beam[BEAM_WIDTH];
    int parent[MAX];
    int visited[MAX] = {0};

    // Initialize
    for (int i = 0; i < n; i++) parent[i] = -1;

    beam[0].node = start;
    beam[0].heuristic = h[start];
    int beamSize = 1;
    visited[start] = 1;

    while (beamSize > 0) {
        Node nextBeam[BEAM_WIDTH * MAX]; // allow enough space for expansions
        int nextSize = 0;

        // Expand all nodes in current beam
        for (int i = 0; i < beamSize; i++) {
            int u = beam[i].node;
            if (u == goal) {
                // Reconstruct path
                int path[MAX], pathLen = 0;
                for (int v = goal; v != -1; v = parent[v]) {
                    path[pathLen++] = v;
                }
                printf("Path: ");
                for (int j = pathLen - 1; j >= 0; j--) {
                    printf("%d", path[j]);
                    if (j > 0) printf(" -> ");
                }
                printf("\nGoal reached!\n");
                return;
            }

            for (int v = 0; v < n; v++) {
                if (graph[u][v] && !visited[v]) {
                    nextBeam[nextSize].node = v;
                    nextBeam[nextSize].heuristic = h[v];
                    parent[v] = u;
                    visited[v] = 1;
                    nextSize++;
                }
            }
        }

        // Sort nextBeam by heuristic (best first)
        for (int i = 0; i < nextSize - 1; i++) {
            for (int j = i + 1; j < nextSize; j++) {
                if (nextBeam[j].heuristic < nextBeam[i].heuristic) {
                    Node temp = nextBeam[i];
                    nextBeam[i] = nextBeam[j];
                    nextBeam[j] = temp;
                }
            }
        }

        // Keep only BEAM_WIDTH best nodes
        beamSize = (nextSize < BEAM_WIDTH) ? nextSize : BEAM_WIDTH;
        for (int i = 0; i < beamSize; i++) {
            beam[i] = nextBeam[i];
        }
    }

    printf("Goal not found.\n");
}

int main() {
    int n = 6;
    int graph[MAX][MAX] = {
        {0,1,1,0,0,0},
        {1,0,1,1,0,0},
        {1,1,0,0,1,0},
        {0,1,0,0,1,1},
        {0,0,1,1,0,1},
        {0,0,0,1,1,0}
    };
    int h[MAX] = {5, 3, 4, 2, 6, 1}; // lower heuristic = better
    int start = 0, goal = 4;

    beamSearch(graph, h, start, goal, n);
    return 0;
}
