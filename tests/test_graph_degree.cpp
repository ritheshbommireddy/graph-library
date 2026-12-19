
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
    int deg1 = g.getDegree(1);
    int deg2 = g.getDegree(2);
    int deg3 = g.getDegree(3);
    int deg4 = g.getDegree(4);
    int deg5 = g.getDegree(5);

    assert(deg1 == 2);
    assert(deg2 == 2);
    assert(deg3 == 1);
    assert(deg4 == 1);
    assert(deg5 == -1); //Invalid ID

    std::cout << "Undirected graph tests passed!\n";
    return 0;
}
