
#include <iostream>
#include <cassert>
#include "../include/graph.h"

int main() {
    graph g;

    for (int i = 0; i < 7; i++) {
        g.addVertex();
    }

    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(4, 5);

    auto components = g.connectedComponenets();

    assert(components.size() == 4);

    for (const auto& component : components) {
        for (int vertex : component) {
            std::cout << vertex << " ";
        }
        std::cout << '\n';
    }

    std::cout << "Connected components test passed!\n";

    return 0;
}
