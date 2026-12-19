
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

    // Run BFS from vertex 1
    BFSResult res = g.BFS(1);

    cout << "Traversal Order: ";
    for (int v : res.order)
        cout << v << " ";
    cout << '\n';

    cout << "\nDistances:\n";
    for (int i = 1; i <= 7; i++)
        cout << "Vertex " << i << ": " << res.distances[i] << '\n';

    cout << "\nParents:\n";
    for (int i = 1; i <= 7; i++)
        cout << "Vertex " << i << ": " << res.parents[i] << '\n';

    return 0;
}
