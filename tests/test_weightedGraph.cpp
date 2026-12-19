
#include <iostream>
#include <stdexcept>
#include "../include/weightedGraph.h"

using namespace std;

class TestWeightedGraph : public weightedGraph {
public:
    int getWeight(int u, int v) const {
        for (const auto& edge : adj[u - 1]) {
            if (edge.first == v) {
                return edge.second;
            }
        }
        return -1;
    }
};

int main() {
    TestWeightedGraph g;

    g.addVertex();
    g.addVertex();
    g.addVertex();

    // Test 1: Add weighted edge
    try {
        g.addEdge(1, 2, 10);
        cout << "Test 1 passed: Edge added\n";
    }
    catch (const exception& e) {
        cout << "Test 1 failed: " << e.what() << '\n';
    }

    // Test 2: Verify both directions and weights
    cout << "Weight of 1 -> 2: " << g.getWeight(1, 2) << '\n';
    cout << "Weight of 2 -> 1: " << g.getWeight(2, 1) << "\n\n";

    // Test 3: Duplicate with different weight
    try {
        g.addEdge(1, 2, 20);
        cout << "Test 3 failed: Duplicate accepted\n";
    }
    catch (const invalid_argument&) {
        cout << "Test 3 passed: Duplicate rejected\n";
    }

    // Test 4: Negative weight
    try {
        g.addEdge(2, 3, -5);
        cout << "Test 4 passed: Negative weight accepted\n";
    }
    catch (const exception& e) {
        cout << "Test 4 failed: " << e.what() << '\n';
    }

    // Test 5: Self-loop
    try {
        g.addEdge(1, 1, 10);
        cout << "Test 5 failed: Self-loop accepted\n";
    }
    catch (const invalid_argument&) {
        cout << "Test 5 passed: Self-loop rejected\n";
    }

    // Test 6: Invalid vertex
    try {
        g.addEdge(1, 5, 10);
        cout << "Test 6 failed: Invalid vertex accepted\n";
    }
    catch (const out_of_range&) {
        cout << "Test 6 passed: Invalid vertex rejected\n";
    }

    return 0;
}
