#include "../include/graph.h"

void graph:: addEdge(int u, int v){
    if(!isValidVertex(u)){
        throw std::out_of_range("Vertex u is out of range: " + std::to_string(u));
    }
    else if(!isValidVertex(v)){
        throw std::out_of_range("Vertex v is out of range: " + std::to_string(v));
    }
    else if(u == v){
        throw std::invalid_argument("Both the input vertices are Same: " + std::to_string(u));
    }
    else if(isNeighbour(u,v) || isNeighbour(v,u)){
        throw std::invalid_argument("The edge already exists");
    }
    else{
        adj[u-1].push_back({v,1});
        adj[v-1].push_back({u,1});
        degree[u]++;
        degree[v]++;
    }
}

int graph::addVertex(){
    int id = graphBase::addVertex();

    degree.push_back(0);

    return id;
}

int graph :: getDegree(int vertex) const {
    if(isValidVertex(vertex))
        return degree[vertex];
    else return -1;
}

std::vector<std::vector<int>> graph :: connectedComponenets() const {
    std::vector<bool> visited(vertexCount() + 1, false);
    std::vector<std::vector<int>> components;

    for(int i = 1; i<= vertexCount(); i++){
        if(!visited[i]){
            std::vector<int> component;
            DFSHelper(i, visited, component);
            components.push_back(component);
        }
    }
    return components;
}

