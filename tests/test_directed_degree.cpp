
#include <iostream>
#include <cassert>
#include "../include/directedGraph.h"

int main() {
    directedGraph g;

    // Add vertices
    for (int i = 0; i < 4; i++) {
        g.addVertex();
    }

    assert(g.vertexCount() == 4);

    // Add directed edges
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(3, 2);
    g.addEdge(4, 1);

    // Expected:
    // Vertex 1: in = 1, out = 2
    // Vertex 2: in = 2, out = 0
    // Vertex 3: in = 0, out = 1
    // Vertex 4: in = 0, out = 1

    std::cout << "Directed graph tests passed!\n";
    return 0;
}
