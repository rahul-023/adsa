#include <stdio.h>
#include <stdbool.h>

#define V 5  // number of vertices

void printSolution(int path[]) {
    printf("Hamiltonian Cycle Found: ");
    for (int i = 0; i < V; i++)
        printf("%d ", path[i]);
    printf("%d\n", path[0]); // return to start
}

// Check if vertex v can be added at index 'pos' in the Hamiltonian path
bool isSafe(int v, int graph[V][V], int path[], int pos) {
    // Check adjacency
    if (graph[path[pos - 1]][v] == 0)
        return false;

    // Check if vertex already included
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return false;

    return true;
}

// Recursive function to solve Hamiltonian Cycle problem
bool hamCycleUtil(int graph[V][V], int path[], int pos) {
    // Base case: if all vertices included
    if (pos == V) {
        // Check if last vertex connects back to first
        if (graph[path[pos - 1]][path[0]] == 1)
            return true;
        else
            return false;
    }

    // Try next vertex
    for (int v = 1; v < V; v++) {
        if (isSafe(v, graph, path, pos)) {
            path[pos] = v;
            if (hamCycleUtil(graph, path, pos + 1) == true)
                return true;
            // Backtrack
            path[pos] = -1;
        }
    }

    return false;
}

// Main function
bool hamCycle(int graph[V][V]) {
    int path[V];
    for (int i = 0; i < V; i++)
        path[i] = -1;

    // Start at vertex 0
    path[0] = 0;

    if (hamCycleUtil(graph, path, 1) == false) {
        printf("No Hamiltonian Cycle exists.\n");
        return false;
    }

    printSolution(path);
    return true;
}

// Driver code
int main() {
    // Example adjacency matrix
    int graph[V][V] = {
        {0, 1, 0, 1, 0},
        {1, 0, 1, 1, 1},
        {0, 1, 0, 0, 1},
        {1, 1, 0, 0, 1},
        {0, 1, 1, 1, 0}
    };

    hamCycle(graph);
    return 0;
}
