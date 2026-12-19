
#include <iostream>
#include "../include/graph.h"

using namespace std;

int main() {
    graph g;

    // Create 7 vertices
    for (int i = 0; i < 7; i++) {
        g.addVertex();
    }

    // Create graph
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);
    g.addEdge(2, 5);
    g.addEdge(3, 6);

    // Run DFS from vertex 1
    std::vector<int> dfsResult = g.DFS(1);

    cout << "Traversal Order: ";
    for (int v : dfsResult)
        cout << v << " ";
    cout << '\n';

    return 0;
}
