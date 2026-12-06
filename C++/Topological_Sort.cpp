// Topological Sort - Directed Acyclic Graph (DAG)

// Linear Ordering of vertices in a directed graph such that for every directed edge u -> v, vertex u comes before v in the ordering.

#include <iostream>
#include <vector>
#include <list>

using namespace std;

class Graph {
    int V; // Number of vertices
    list<int> *adj; // Pointer to an array containing adjacency lists

public:
    Graph(int V) {
        this->V = V;
        adj = new list<int>[V];
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v); // Add v to u's list
    }

    void topologicalSort(int curr, vector<bool> &visited, list<int> &ans) {
        visited[curr] = true; // Mark the current node as visited

        // Recur for all the vertices adjacent to this vertex
        for (int neighbor : adj[curr]) {
            if (!visited[neighbor]) {
                topologicalSort(neighbor, visited, ans);
            }
        }

        // Push current vertex to result list which stores the topological sort
        ans.push_front(curr);
    }
};


int main() {
    Graph g(6); // Create a graph with 6 vertices

    // Add edges to the graph
    g.addEdge(5, 2);
    g.addEdge(5, 0);
    g.addEdge(4, 0);
    g.addEdge(4, 1);
    g.addEdge(2, 3);
    g.addEdge(3, 1);

    vector<bool> visited(6, false); // Keep track of visited vertices
    list<int> ans; // List to store the topological sort result

    // Perform topological sort for all vertices
    for (int i = 0; i < 6; i++) {
        if (!visited[i]) {
            g.topologicalSort(i, visited, ans);
        }
    }

    // Print the topological sort result
    cout << "Topological Sort: ";
    for (int vertex : ans) {
        cout << vertex << " ";
    }
    cout << endl;

    return 0;
}