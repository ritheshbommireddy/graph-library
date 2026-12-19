#include <iostream>
#include "../include/weightedGraph.h"
#include <vector>
using namespace std;

int main(){
    weightedGraph g;

    for(int i = 0; i<5; i++){
        g.addVertex();
    }

    g.addEdge(1,2,2);
    g.addEdge(1,5,6);
    g.addEdge(2,3,3);
    g.addEdge(2,4,4);
    g.addEdge(2,5,8);
    g.addEdge(3,4,5);
    g.addEdge(3,5,7);
    g.addEdge(4,5,1);

    vector<long long> dist = g.dijkstra(1);
    MSTResult res = g.minimumSpanningTree();

    cout<<"distance = ";
    for(auto v : dist){
        cout<<v<<" ";
    }
    cout<<"\n";

    cout<<"Total Weight = "<<res.totalWeight<<"\n";
}