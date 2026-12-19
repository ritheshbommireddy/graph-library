#include <iostream>
#include <cassert>
#include "../include/weightedGraph.h"

int main(){
    weightedGraph g;

    for(int i = 0; i<5; i++){
        g.addVertex();
    }

    g.addEdge(1,2,2);
    g.addEdge(1,3,3);
    g.addEdge(2,3,1);
    g.addEdge(2,4,4);
    g.addEdge(3,4,5);
    g.addEdge(3,5,6);
    g.addEdge(4,5,7);

    MSTResult result = g.minimumSpanningTree();

    assert(result.edges.size() == 4);
    assert(result.totalWeight == 13);

    std::cout<<"Test 1 Passed: Normal connected graph\n";

    weightedGraph g2;
    for(int i = 0; i<4; i++){
        g2.addVertex();
    }

    g2.addEdge(1,2,-5);
    g2.addEdge(1,3,0);
    g2.addEdge(2,3,2);
    g2.addEdge(2,4,3);
    g2.addEdge(3,4,1);

    MSTResult result2 = g2.minimumSpanningTree();

    assert(result2.edges.size() == 3);
    assert(result2.totalWeight == -4);

    std::cout<<"Test 2 Passed: Negative and zero weight edges\n";

    weightedGraph g3;
    for(int i = 0; i<4; i++){
        g3.addVertex();
    }
    g3.addEdge(1,2,5);
    g3.addEdge(3,4,2);

    bool exceptionCaught = false;

    try{
        MSTResult result3 = g3.minimumSpanningTree();
    } catch(const std::invalid_argument&){
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout<<"Test 3 Passed: Disconnected graph detected\n";

    weightedGraph g4;
    g4.addVertex();
    MSTResult result4 = g4.minimumSpanningTree();

    assert(result4.edges.empty());
    assert(result4.totalWeight == 0);
    std::cout<<"Test 4 passed: Single Vertex Graph\n";

    weightedGraph g5;
    g5.minimumSpanningTree();
    MSTResult result5 = g5.minimumSpanningTree();

    assert(result5.edges.empty());
    assert(result5.totalWeight == 0);

    std::cout<<"Test 5 Passed: Empty Graph\n";

    weightedGraph g6;
    for(int i = 0; i<4;i++){
        g6.addVertex();
    }

    g6.addEdge(1,2,1);
    g6.addEdge(1,3,1);
    g6.addEdge(1,4,1);
    g6.addEdge(2,3,1);
    g6.addEdge(2,4,1);
    g6.addEdge(3,4,1);

    MSTResult result6 = g6.minimumSpanningTree();

    assert(result6.edges.size() == 3);
    assert(result6.totalWeight == 3);

    std::cout<<"Test 6 Passed: Multiple possible MSTs\n";
    
    return 0;
}