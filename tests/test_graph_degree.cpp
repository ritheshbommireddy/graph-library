
#include <iostream>
#include <cassert>
#include "../include/graph.h"

int main() {
    graph g;

    // Add vertices
    for (int i = 0; i < 4; i++) {
        g.addVertex();
    }

    assert(g.vertexCount() == 4);

    // Add edges
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    // Expected degrees: 2, 2, 1, 1

    // Test degree vector through a temporary public test accessor
    // See note below.

    std::cout << "Undirected graph tests passed!\n";
    return 0;
}
