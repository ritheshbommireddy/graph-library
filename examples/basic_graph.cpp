#include "../include/graph.h"
#include <iostream>
#include <vector>

int main(){
    graph g;
    for(int i = 0; i<5; i++){
        g.addVertex();
    }
    g.addEdge(1,2);
    g.addEdge(1,3);
    g.addEdge(2,3);
    g.addEdge(2,4);
    g.addEdge(3,5);

    std::cout<<"BFS Traversal: ";
    BFSResult bfsResult = g.BFS(1);
    std::vector<int> bfsOrder = bfsResult.order;
    for(auto vertex : bfsOrder){
        std::cout<<vertex<<" ";
    }
    std::cout<<"\n";
    std::cout<<"DFS Traversal: ";
    std::vector<int> dfsOrder = g.DFS(1);
    for(int vertex : dfsOrder){
        std::cout<<vertex<<" ";
    }
    std::cout<<"\n";
    return 0;
}