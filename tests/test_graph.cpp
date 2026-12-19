#include <iostream>
#include <stdexcept>
#include "../include/graph.h"

using namespace std;

int main(){
    graph g;

    cout <<"Inital Vertices: "<<g.vertexCount()<<endl;

    g.addVertex();
    g.addVertex();
    g.addVertex();

    cout<<"Total Vertices: "<<g.vertexCount()<<endl;

    try{
        g.addEdge(1,2);
        cout<<"Test 1 passed: Edge(1,2) added\n";
    }
    catch(const exception& e){
        cout<<"Test 1 Failed: "<< e.what()<<"\n";
    }

    cout<<"Is 2 a neighbour of 1? " << g.isNeighbour(1,2)<<"\n";
    cout<<"Is 1 a neighbour of 2? " << g.isNeighbour(2,1)<<"\n";

    try{
        g.addEdge(2,1);
        cout<<"Test 2 failed: Duplicate Edge Accepted\n";
    }
    catch(const invalid_argument& e){
        cout<<"Test 2 Passed: Duplicate rejected\n";
    }

    try{
        g.addEdge(3,3);
        cout<<"Test 3 Failed : Accepted Self Loop\n";
    }
    catch(const invalid_argument& e){
        cout<<"Test 3 passed: Rejected Self-loop "<< e.what()<<endl;
    }

    try{
        g.addEdge(1,5);
        cout <<"Test 4 failed: Invalid Vertex accepted\n";
    }
    catch(const out_of_range& e){
        cout<< "Test 4 Passed : Invalid vertex rejected\n";
    }
    return 0;
}