#include "../include/directedGraph.h"

void directedGraph:: addEdge(int u, int v){
    if(!isValidVertex(u)){
        throw std::out_of_range("Vertex u is out of range: " + std::to_string(u));
    }
    else if(!isValidVertex(v)){
        throw std::out_of_range("Vertex v is out of range: " + std::to_string(v));
    }
    else if(u == v){
        throw std::invalid_argument("Both the argument are same: " + std::to_string(u));
    }
    else if(isNeighbour(u,v)){
        throw std::invalid_argument("Edge already exists");
    }
    else{
        adj[u-1].push_back({v,1});
        inDegree[v]++;
        outDegree[u]++;
    }
}

int directedGraph:: addVertex(){
    int id = graphBase::addVertex();
    inDegree.push_back(0);
    outDegree.push_back(0);
    return id;
}

int directedGraph :: getIndegree(int vertex) const {
    if(isValidVertex(vertex))
        return inDegree[vertex];
    else return -1;
}

int directedGraph :: getOutdegree(int vertex) const{
    if(isValidVertex(vertex))
        return outDegree[vertex];
    else return -1;
}

std::vector<int> directedGraph :: topologicalSort() const {
    std::priority_queue<int> pq;
    std::vector<int> result;
    auto indegreecopy = inDegree;
    for(int i = 1; i<= vertexCount(); i++){
        if(indegreecopy[i] == 0) pq.push(-i);
    }
    while(!pq.empty()){
        int cur = -pq.top();
        result.push_back(cur);
        pq.pop();
        for(const auto& edge : adj[cur-1]){
            int neighbor = edge.first;
            indegreecopy[neighbor]--;
            if(indegreecopy[neighbor] == 0) pq.push(-neighbor);
        }
    }
    if(result.size() != vertexCount()){
        throw std::invalid_argument("Topological Sorting is not possible: graph contains a cycle");
    }
    return result;
}

bool directedGraph :: isBipartite() const {
    throw std::invalid_argument("Bipartite is not Defined for Directed Graphs");
}