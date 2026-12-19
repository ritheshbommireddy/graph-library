#include <iostream>
#include <cassert>
#include <limits>
#include <vector>
#include "../include/weightedDirectedGraph.h"
#include "../include/weightedGraph.h"

using namespace std;

void testNegativeEdgesWithoutNegativeCycle() {
    WeightedDirected g;

    for(int i = 0; i < 4; i++){
        g.addVertex();
    }

    g.addEdge(1,2,4);
    g.addEdge(1,3,5);
    g.addEdge(2,4,-2);
    g.addEdge(4,3,3);

    auto dist = g.bellmanFord(1);

    assert(dist[1] == 0);
    assert(dist[2] == 4);
    assert(dist[3] == 5);
    assert(dist[4] == 2);

    cout<<"Negative Edges without negative cycle: PASSED\n";
}

void testReachableNegativeCycle(){
    WeightedDirected g;

    for(int i = 0; i<3; i++){
        g.addVertex();
    }

    g.addEdge(1,2,2);
    g.addEdge(2,3,-4);
    g.addEdge(3,2,1);

    bool thrown = false;

    try{
        g.bellmanFord(1);
    }catch(const invalid_argument){
        thrown = true;
    }
    assert(thrown);

    cout<<"Reachable Negative Cycle: PASSED\n";
}

void testUNreachableNegativeCycle() {
    WeightedDirected g;
    for(int i = 0; i < 4; i++){
        g.addVertex();
    }

    g.addEdge(1,2,5);
    g.addEdge(3,4,-4);
    g.addEdge(4,3,1);

    auto dist = g.bellmanFord(1);

    assert(dist[1] == 0);
    assert(dist[2] == 5);
    assert(dist[3] == numeric_limits<long long>::max());
    assert(dist[4] == numeric_limits<long long>::max());

    cout<<"Unreachable negative cycle : PASSED\n";
}

void testInvalidSource(){
    WeightedDirected g;

    g.addVertex();
    g.addVertex();

    bool thrown = false;

    try{
        g.bellmanFord(3);
    }catch(const invalid_argument){
        thrown = true;
    }
    assert(thrown);

    cout<<"Invalid Source: PASSED\n";
}

void testUndirecetdNegativeEdge(){
    weightedGraph g;

    g.addVertex();
    g.addVertex();

    g.addEdge(1,2,-5);

    bool thrown = false;

    try{
        g.bellmanFord(1);
    }catch(const invalid_argument){
        thrown = true;
    }
    assert(thrown);

    cout<<"Undirected Negative Edge Passed\n";
}

void testEmptyGraph(){
    weightedGraph g;

    bool thrown = false;

    try{
        g.bellmanFord(1);
    }catch(const invalid_argument){
        thrown = true;
    }

    assert(thrown);
    cout<<"EMpty Graph: PASSED\n";
}

int main(){
    testNegativeEdgesWithoutNegativeCycle();
    testReachableNegativeCycle();
    testUNreachableNegativeCycle();
    testInvalidSource();
    testUndirecetdNegativeEdge();

    cout<<"\n All Bellman Ford test passed";
    return 0;
}