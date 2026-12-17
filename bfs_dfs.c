#include <stdio.h>
#include <stdbool.h>

#define V 6 // Total number of vertices (nodes) in the graph


const char labels[V] = {'A', 'B', 'C', 'D', 'E', 'F'};


int graph[V][V] = {
    {0, 1, 1, 0, 0, 0}, 
    {1, 0, 0, 1, 1, 0}, 
    {1, 0, 0, 0, 0, 1}, 
    {0, 1, 0, 0, 0, 0}, 
    {0, 1, 0, 0, 0, 1}, 
    {0, 0, 1, 0, 1, 0}  
};

// Breadth-First Search (BFS)
void bfs(int start) {
    bool visited[V] = {false}; // Tracks nodes already added to the queue
    int queue[V];
    int front = 0, rear = 0;   

    // Start by marking the source node visited and placing it in the queue
    visited[start] = true;
    queue[rear++] = start;

    printf("BFS traversal: ");
    while (front < rear) {
        // Take the oldest node from the front of the queue and visit it
        int current = queue[front++];
        printf("%c", labels[current]);

        // Check all possible neighbors of 'current'
        for (int i = 0; i < V; i++) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = true;     
                queue[rear++] = i;     
            }
        }

        // Print arrow only if there are still more nodes in the queue
        if (front < rear) {
            printf(" -> ");
        }
    }
    printf("\n");
}

// Helper for recursive DFS
void dfsRecursiveHelper(int current, bool visited[], bool *first) {
    visited[current] = true;

    // Skip the arrow before the very first printed node
    if (!(*first)) {
        printf(" -> ");
    }
    printf("%c", labels[current]);
    *first = false;

    // Immediately dive into the first unvisited neighbor
    for (int i = 0; i < V; i++) {
        if (graph[current][i] == 1 && !visited[i]) {
            dfsRecursiveHelper(i, visited, first);
        }
    }
}

// Wrapper that sets up visited tracking and prints the recursive DFS line
void dfsRecursive(int start) {
    bool visited[V] = {false};
    bool first = true;

    printf("DFS (recursive) traversal: ");
    dfsRecursiveHelper(start, visited, &first);
    printf("\n");
}

// Iterative DFS
void dfsIterative(int start) {
    bool visited[V] = {false};
    int stack[V * V];
    int top = -1; 
    bool first = true;

    stack[++top] = start; // Push starting node onto the stack

    printf("DFS (iterative) traversal: ");
    while (top >= 0) {
        int current = stack[top--]; // Pop the most recently pushed node

        // A node may be pushed more than once, so only process it once
        if (!visited[current]) {
            visited[current] = true;

            if (!first) {
                printf(" -> ");
            }
            printf("%c", labels[current]);
            first = false;

            // Push in reverse order so smaller indices sit on top and pop first
            for (int i = V - 1; i >= 0; i--) {
                if (graph[current][i] == 1 && !visited[i]) {
                    stack[++top] = i;
                }
            }
        }
    }
    printf("\n");
}

int main(void) {
    int startNode = 0; // 0 corresponds to 'A'

    bfs(startNode);
    dfsRecursive(startNode);
    dfsIterative(startNode);

    return 0;
}