
#include <iostream>
#include <stdexcept>
#include "../include/weightedDirectedGraph.h"

using namespace std;

class TestWeightedDirected : public WeightedDirected {
public:
    int getWeight(int u, int v) const {
        for (const auto& edge : adj[u-1]) {
            if (edge.first == v) return edge.second;
        }
        return -999;
    }
};

int main() {
    TestWeightedDirected g;

    g.addVertex();
    g.addVertex();
    g.addVertex();

    // Test 1: Add directed weighted edge
    g.addEdge(1, 2, 10);
    cout << "Test 1: " << g.getWeight(1, 2) << '\n';

    // Test 2: Reverse edge should be independent
    g.addEdge(2, 1, 20);
    cout << "Test 2: " << g.getWeight(2, 1) << '\n';

    // Test 3: Duplicate edge
    try {
        g.addEdge(1, 2, 30);
        cout << "Test 3 failed\n";
    } catch (const invalid_argument&) {
        cout << "Test 3 passed\n";
    }

    // Test 4: Self-loop
    try {
        g.addEdge(1, 1, 5);
        cout << "Test 4 failed\n";
    } catch (const invalid_argument&) {
        cout << "Test 4 passed\n";
    }

    // Test 5: Invalid vertex
    try {
        g.addEdge(1, 5, 5);
        cout << "Test 5 failed\n";
    } catch (const out_of_range&) {
        cout << "Test 5 passed\n";
    }

    return 0;
}
