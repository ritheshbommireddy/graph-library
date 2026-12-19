#include "../include/weightedDirectedGraph.h"

void WeightedDirected::addEdge(int u, int v, int weight){
    if(!isValidVertex(u)){
        throw std::out_of_range("Vertex u is out of range: " + std::to_string(u));
    }
    else if(!isValidVertex(v)){
        throw std::out_of_range("Vertex v is out of range: " + std::to_string(v));
    }
    else if(u == v){
        throw std::invalid_argument("Both the Vertices are same: " + std::to_string(u));
    }
    else if(isNeighbour(u,v)){
        throw std::invalid_argument("Edge already exists");
    }
    else{
        adj[u-1].push_back({v,weight});
        outDegree[u]++;
        inDegree[v]++;
        if(weight < 0) negEdgeCounter++;
    }
}

int WeightedDirected :: addVertex(){
    int id = graphBase::addVertex();
    inDegree.push_back(0);
    outDegree.push_back(0);
    return id;
}

int WeightedDirected :: getIndegree(int vertex) const {
    if(isValidVertex(vertex))
        return inDegree[vertex];
    else return -1;
    }

int WeightedDirected :: getOutdegree(int vertex) const {
    if(isValidVertex(vertex))
        return outDegree[vertex];
    else return -1;
    }

bool WeightedDirected :: isBipartite() const {
    throw std::invalid_argument("Bipartite Function is not defined for Directed Graphs");
}