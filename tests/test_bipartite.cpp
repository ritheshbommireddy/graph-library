
#include <iostream>
#include <cassert>
#include <stdexcept>

#include "../include/graph.h"
#include "../include/directedGraph.h"
#include "../include/weightedGraph.h"
#include "../include/weightedDirectedGraph.h"

using namespace std;

int main() {

    // TEST 1: Normal bipartite graph
    {
        graph g;

        for (int i = 0; i < 4; i++)
            g.addVertex();

        g.addEdge(1, 2);
        g.addEdge(1, 3);
        g.addEdge(2, 4);
        g.addEdge(3, 4);

        assert(g.isBipartite());

        cout << "Test 1 passed: Bipartite graph\n";
    }

    // TEST 2: Non-bipartite graph (triangle)
    {
        graph g;

        for (int i = 0; i < 3; i++)
            g.addVertex();

        g.addEdge(1, 2);
        g.addEdge(2, 3);
        g.addEdge(3, 1);

        assert(!g.isBipartite());

        cout << "Test 2 passed: Non-bipartite graph\n";
    }

    // TEST 3: Disconnected graph with an odd cycle
    {
        graph g;

        for (int i = 0; i < 6; i++)
            g.addVertex();

        g.addEdge(1, 2);
        g.addEdge(3, 4);
        g.addEdge(4, 5);
        g.addEdge(5, 3);

        assert(!g.isBipartite());

        cout << "Test 3 passed: Disconnected graph with odd cycle\n";
    }

    // TEST 4: Weighted bipartite graph
    {
        weightedGraph g;

        for (int i = 0; i < 4; i++)
            g.addVertex();

        g.addEdge(1, 2, 10);
        g.addEdge(1, 3, -5);
        g.addEdge(2, 4, 0);
        g.addEdge(3, 4, 20);

        assert(g.isBipartite());

        cout << "Test 4 passed: Weighted bipartite graph\n";
    }

    // TEST 5: Directed graph should throw exception
    {
        directedGraph g;

        for (int i = 0; i < 3; i++)
            g.addVertex();

        bool exceptionThrown = false;

        try {
            g.isBipartite();
        }
        catch (const invalid_argument&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);

        cout << "Test 5 passed: Directed graph exception\n";
    }

    // TEST 6: Weighted directed graph should throw exception
    {
        WeightedDirected g;

        for (int i = 0; i < 3; i++)
            g.addVertex();

        bool exceptionThrown = false;

        try {
            g.isBipartite();
        }
        catch (const invalid_argument&) {
            exceptionThrown = true;
        }

        assert(exceptionThrown);

        cout << "Test 6 passed: Weighted directed graph exception\n";
    }

    // TEST 7: Empty graph
    {
        graph g;

        assert(g.isBipartite());

        cout << "Test 7 passed: Empty graph\n";
    }

    cout << "\nAll bipartite tests passed!\n";

    return 0;
}
