
#include <iostream>
#include <vector>
#include <cassert>
#include <stdexcept>
#include "../include/directedGraph.h"

using namespace std;

int main() {

    // TEST 1: Normal DAG
    {
        directedGraph g;

        for (int i = 0; i < 5; i++) {
            g.addVertex();
        }

        g.addEdge(1, 2);
        g.addEdge(1, 3);
        g.addEdge(2, 4);
        g.addEdge(3, 4);
        g.addEdge(4, 5);

        vector<int> expected = {1, 2, 3, 4, 5};
        vector<int> result = g.topologicalSort();

        assert(result == expected);

        cout << "Test 1 passed: Normal DAG\n";
    }

    // TEST 2: Multiple valid topological orderings
    {
        directedGraph g;

        for (int i = 0; i < 4; i++) {
            g.addVertex();
        }

        g.addEdge(1, 3);
        g.addEdge(2, 3);
        g.addEdge(3, 4);

        vector<int> expected = {1, 2, 3, 4};
        vector<int> result = g.topologicalSort();

        assert(result == expected);

        cout << "Test 2 passed: Lexicographically smallest ordering\n";
    }

    // TEST 3: Directed graph containing a cycle
    {
        directedGraph g;

        for (int i = 0; i < 3; i++) {
            g.addVertex();
        }

        g.addEdge(1, 2);
        g.addEdge(2, 3);
        g.addEdge(3, 1);

        bool exceptionThrown = false;

        try {
            g.topologicalSort();
        }
        catch (const invalid_argument& e) {
            exceptionThrown = true;
            cout << "Cycle detected: " << e.what() << '\n';
        }

        assert(exceptionThrown);

        cout << "Test 3 passed: Cycle detection\n";
    }

    // TEST 4: Empty graph
    {
        directedGraph g;

        vector<int> result = g.topologicalSort();

        assert(result.empty());

        cout << "Test 4 passed: Empty graph\n";
    }

    cout << "\nAll topological sorting tests passed!\n";

    return 0;
}
