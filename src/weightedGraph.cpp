#include "../include/weightedGraph.h"

void weightedGraph :: addEdge(int u, int v, int weight){
    if(!isValidVertex(u)){
        throw std::out_of_range("Vertex u is out of range: " + std::to_string(u));
    }
    else if(!isValidVertex(v)){
        throw std::out_of_range("Vertex v is out of Range: " + std::to_string(v));
    }
    else if(u == v){
        throw std::invalid_argument("Both the Vertices are same: " + std::to_string(u));
    }
    else if(isNeighbour(u,v) || isNeighbour(v,u)){
        throw std::invalid_argument("Edge already exists");
    }
    else{
        adj[u-1].push_back({v,weight});
        adj[v-1].push_back({u,weight});
        degree[u]++;
        degree[v]++;
        if(weight < 0) negEdgeCounter++;
    }
}

int weightedGraph :: addVertex(){
    int id = graphBase :: addVertex();
    degree.push_back(0);
    return id;
}

int weightedGraph :: getDegree(int vertex) const {
    if(isValidVertex(vertex))
        return degree[vertex];
    else return -1;
}

MSTResult weightedGraph :: minimumSpanningTree() const{
    int n = vertexCount();
    std::vector<bool> visited(n+1, false);

    std::priority_queue<
        std::pair<int, std::pair<int,int>>,
        std::vector<std::pair<int, std::pair<int,int>>>,
        std::greater<>
    > pq;
    MSTResult result;

    if(n == 0) return MSTResult{};

    visited[1] = true;

    for(const auto& edge : adj[0]){
        pq.push({edge.second, {1,edge.first}});
    }

    while(!pq.empty() && result.edges.size() < n - 1){
        auto [weight, endpoints] = pq.top();
        pq.pop();

        auto [parent, vertex] = endpoints;

        if(visited[vertex]) continue;
        visited[vertex] = true;

        result.edges.push_back({parent, vertex});
        result.totalWeight += weight;

        for(const auto& edge : adj[vertex - 1]){
            int neighbour = edge.first;
            int edgeWeight = edge.second;

            if(!visited[neighbour]){
                pq.push({edgeWeight, {vertex, neighbour}});
            }
        }
    }

    if(result.edges.size() != n - 1){
        throw std::invalid_argument("Minimum Spanning Tree does not exist: graph is disconnected");
    }
    return result;   
}