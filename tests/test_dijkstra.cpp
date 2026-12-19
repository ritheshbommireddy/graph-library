
#include <iostream>
#include <cassert>
#include <stdexcept>
#include <vector>
#include "../include/weightedGraph.h"
#include "../include/weightedDirectedGraph.h"
#include "../include/graph.h"

using namespace std;

void testUndirectedDijkstra() {
    weightedGraph g;

    for (int i = 0; i < 5; i++) g.addVertex();

    g.addEdge(1, 2, 4);
    g.addEdge(1, 3, 1);
    g.addEdge(3, 2, 2);
    g.addEdge(2, 4, 1);
    g.addEdge(3, 4, 5);

    auto dist = g.dijkstra(1);

    assert(dist[1] == 0);
    assert(dist[2] == 3);
    assert(dist[3] == 1);
    assert(dist[4] == 4);
    assert(dist[5] == numeric_limits<long long>::max());

    cout << "Undirected Dijkstra passed\n";
}

void testDirectedDijkstra() {
    WeightedDirected g;

    for (int i = 0; i < 4; i++) g.addVertex();

    g.addEdge(1, 2, 5);
    g.addEdge(1, 3, 2);
    g.addEdge(3, 2, 1);
    g.addEdge(2, 4, 3);
    g.addEdge(3, 4, 10);

    auto dist = g.dijkstra(1);

    assert(dist[1] == 0);
    assert(dist[2] == 3);
    assert(dist[3] == 2);
    assert(dist[4] == 6);

    cout << "Directed Dijkstra passed\n";
}

void testZeroWeightEdge() {
    weightedGraph g;

    for (int i = 0; i < 3; i++) g.addVertex();

    g.addEdge(1, 2, 0);
    g.addEdge(2, 3, 5);
    g.addEdge(1, 3, 10);

    auto dist = g.dijkstra(1);

    assert(dist[1] == 0);
    assert(dist[2] == 0);
    assert(dist[3] == 5);

    cout << "Zero-weight edge test passed\n";
}

void testNegativeWeightRejection() {
    weightedGraph g;

    for (int i = 0; i < 3; i++) g.addVertex();

    g.addEdge(1, 2, -5);

    bool thrown = false;

    try {
        g.dijkstra(1);
    }
    catch (const invalid_argument&) {
        thrown = true;
    }

    assert(thrown);

    cout << "Negative-weight rejection passed\n";
}

void testInvalidSource() {
    weightedGraph g;
    g.addVertex();

    bool thrown = false;

    try {
        g.dijkstra(2);
    }
    catch (const invalid_argument&) {
        thrown = true;
    }

    assert(thrown);

    cout << "Invalid source test passed\n";
}

void testUnweightedGraph() {
    graph g;

    for (int i = 0; i < 4; i++) g.addVertex();

    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(1, 4);

    auto dist = g.dijkstra(1);

    assert(dist[1] == 0);
    assert(dist[2] == 1);
    assert(dist[3] == 2);
    assert(dist[4] == 1);

    cout << "Unweighted graph Dijkstra passed\n";
}

void testLargeWeights(){
    weightedGraph g;
    for(int i = 0; i<3;i++){
        g.addVertex();
    }
    g.addEdge(1, 2, 2000000000);
    g.addEdge(2, 3, 2000000000);
    auto dist = g.dijkstra(1);
    assert(dist[1] == 0);
    assert(dist[2] == 2000000000LL);
    assert(dist[3] == 4000000000LL);
    cout<<"Large Weight Test Passed";
}

int main() {
    testUndirectedDijkstra();
    testDirectedDijkstra();
    testZeroWeightEdge();
    testNegativeWeightRejection();
    testInvalidSource();
    testUnweightedGraph();
    testLargeWeights();

    cout << "\nAll Dijkstra tests passed!\n";
}
