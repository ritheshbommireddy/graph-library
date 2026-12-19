#include "../include/directedGraph.h"
#include <iostream>
#include <vector>
using namespace std;

int main(){
    directedGraph g;

    for(int i = 0; i<5;i++){
        g.addVertex();
    }

    g.addEdge(1,2);
    g.addEdge(1,4);
    g.addEdge(2,3);
    g.addEdge(2,5);
    g.addEdge(4,5);
    g.addEdge(3,5);

    cout<<"Indegree of vertex 2 is " <<g.getIndegree(2)<<"\n";
    cout<<"Outdegree of vertex 2 is " << g.getOutdegree(2)<<"\n";

    vector<int> topoOrder = g.topologicalSort();

    cout<<"Topological Order: ";
    for(auto v : topoOrder){
        cout<<v<<" ";
    }
    cout<<"\n";
}