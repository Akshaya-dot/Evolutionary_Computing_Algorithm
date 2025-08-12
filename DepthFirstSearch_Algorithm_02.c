#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Node for adjacency list
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

// Graph structure
typedef struct Graph {
    int numVertices;
    Node** adjacencyList;
} Graph;

// Create a node
Node* createNode(int vertex) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = vertex;
    newNode->next = NULL;
    return newNode;
}

// Create a graph
Graph* createGraph(int vertices) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = vertices;
    graph->adjacencyList = (Node**)malloc(vertices * sizeof(Node*));

    for (int i = 0; i < vertices; i++)
        graph->adjacencyList[i] = NULL;

    return graph;
}

// Add undirected edge
void addEdge(Graph* graph, int src, int dest) {
    Node* newNode = createNode(dest);
    newNode->next = graph->adjacencyList[src];
    graph->adjacencyList[src] = newNode;

    newNode = createNode(src);
    newNode->next = graph->adjacencyList[dest];
    graph->adjacencyList[dest] = newNode;
}

// DFS (Recursive) - stops when goal is found
void dfs(Graph* graph, int vertex, bool visited[], int goal, bool* found) {
    if (*found) return;

    printf("%d ", vertex);
    visited[vertex] = true;

    if (vertex == goal) {
        *found = true;
        return;
    }

    Node* adjList = graph->adjacencyList[vertex];
    while (adjList != NULL) {
        if (!visited[adjList->vertex]) {
            dfs(graph, adjList->vertex, visited, goal, found);
        }
        adjList = adjList->next;
    }
}


int main() {
    int vertices = 6;
    Graph* graph = createGraph(vertices);

    // Predefined edges
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 5);

    int start = 0;
    int goal = 5;

    printf("DFS Path (start=%d, goal=%d):\n", start, goal);
    bool visitedDFS[100] = {false};
    bool foundDFS = false;
    dfs(graph, start, visitedDFS, goal, &foundDFS);
    printf("\n");

    return 0;
}
