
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

    int in1 = g.getIndegree(1);
    int out1 = g.getOutdegree(1);
    int in2 = g.getIndegree(2);
    int out2 = g.getOutdegree(2);
    int in3 = g.getIndegree(3);
    int out3 = g.getOutdegree(3);
    int in4 = g.getIndegree(4);
    int out4 = g.getOutdegree(4);
    int in5 = g.getIndegree(5);
    int out5 = g.getOutdegree(5);
    assert(in1 == 1 && out1 == 2);
    assert(in2 == 2 && out2 == 0);
    assert(in3 == 0 && out3 == 1);
    assert(in4 == 0 && out4 == 1);
    assert(in5 == -1 && out5 == -1);

    std::cout << "Directed graph tests passed!\n";
    return 0;
}
