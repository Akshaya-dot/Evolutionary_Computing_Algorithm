#include <stdio.h>
#include <string.h>

#define MAX 10
#define BEAM_WIDTH 2
#define MAX_PATH 20

typedef struct {
    int node;
    int heuristic;
    int path[MAX_PATH];
    int pathLen;
} Node;

void beamSearchWithHistory(int graph[MAX][MAX], int h[], int start, int goal, int n) {
    Node beam[BEAM_WIDTH];
    int beamSize = 1;
    int visited[MAX] = {0}; // Track visited nodes

    // Initialize start node path
    beam[0].node = start;
    beam[0].heuristic = h[start];
    beam[0].path[0] = start;
    beam[0].pathLen = 1;
    visited[start] = 1;

    printf("Start at: %d\n", start);

    while (beamSize > 0) {
        Node nextBeam[MAX * MAX];  
        int nextSize = 0;

        for (int i = 0; i < beamSize; i++) {
            int current = beam[i].node;

            if (current == goal) {
                printf("Goal reached! Path: ");
                for (int p = 0; p < beam[i].pathLen; p++) {
                    printf("%d", beam[i].path[p]);
                    if (p < beam[i].pathLen - 1) printf(" -> ");
                }
                printf("\nVisited nodes: ");
                for (int v = 0; v < n; v++) {
                    if (visited[v]) printf("%d ", v);
                }
                printf("\n");
                return;
            }

            for (int v = 0; v < n; v++) {
                if (graph[current][v] && !visited[v]) { 
                    visited[v] = 1; // Mark as visited
                    nextBeam[nextSize] = beam[i];
                    nextBeam[nextSize].node = v;
                    nextBeam[nextSize].heuristic = h[v];
                    nextBeam[nextSize].path[nextBeam[nextSize].pathLen++] = v;
                    nextSize++;
                }
            }
        }

        if (nextSize == 0) {
            printf("Goal not found.\nVisited nodes: ");
            for (int v = 0; v < n; v++) {
                if (visited[v]) printf("%d ", v);
            }
            printf("\n");
            return;
        }

        // Sort nextBeam by heuristic ascending
        for (int i = 0; i < nextSize - 1; i++) {
            for (int j = i + 1; j < nextSize; j++) {
                if (nextBeam[j].heuristic < nextBeam[i].heuristic) {
                    Node temp = nextBeam[i];
                    nextBeam[i] = nextBeam[j];
                    nextBeam[j] = temp;
                }
            }
        }

        // Keep best BEAM_WIDTH nodes
        beamSize = (nextSize < BEAM_WIDTH) ? nextSize : BEAM_WIDTH;
        memcpy(beam, nextBeam, sizeof(Node) * beamSize);

        // Print current beam paths
        printf("Current beam paths:\n");
        for (int i = 0; i < beamSize; i++) {
            for (int p = 0; p < beam[i].pathLen; p++) {
                printf("%d", beam[i].path[p]);
                if (p < beam[i].pathLen - 1) printf(" -> ");
            }
            printf(" (h=%d)\n", beam[i].heuristic);
        }
        printf("\n");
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
    int h[MAX] = {5, 3, 4, 2, 6, 1};
    int start = 0, goal = 5;

    beamSearchWithHistory(graph, h, start, goal, n);

    return 0;
}
