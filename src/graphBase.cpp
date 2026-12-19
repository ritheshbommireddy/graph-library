#include "../include/graphBase.h"

int graphBase :: addVertex(){
    adj.push_back({});
    return adj.size();
}

int graphBase::vertexCount() const {
    return adj.size();
}

bool graphBase::isValidVertex(int id) const{
    return (id >= 1 && id <= adj.size());
}

bool graphBase::isNeighbour(int u, int v) const{
    if(!isValidVertex(u) || !isValidVertex(v)) return false;

    const auto& neighbours = adj[u-1];
    auto it = std::find_if(neighbours.begin(),neighbours.end(),[v](const auto& edge){
        return edge.first == v;
    });
    return it != neighbours.end();
}

BFSResult graphBase::BFS(int start) const {
    if (!isValidVertex(start)) {
        throw std::out_of_range("Invalid vertex ID");
    }

    std::queue<int> q;
    std::vector<bool> visited(vertexCount() + 1, false);
    std::vector<int> result;
    std::vector<int> distances(vertexCount() + 1, -1);
    std::vector<int> parents(vertexCount() + 1, -1);

    visited[start] = true;
    distances[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        result.push_back(current);

        for (const auto& edge : adj[current - 1]) {
            int neighbor = edge.first;
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
                distances[neighbor] = distances[current] + 1;
                parents[neighbor] = current;
            }
        }
    }

    return {result, distances, parents};
}

void graphBase::DFSHelper(int current, std::vector<bool>& visited, std::vector<int>& result) const {
    visited[current] = true;
    result.push_back(current);
    for (const auto& edge : adj[current - 1]) {
        int neighbor = edge.first;
        if (!visited[neighbor]) {
            DFSHelper(neighbor, visited, result);
        }
    }
}

std::vector<int> graphBase::DFS(int start) const {
    if(!isValidVertex(start)) {
        throw std::out_of_range("Invalid vertex ID");
    }

    std::vector<bool> visited(vertexCount() + 1, false);
    std::vector<int> result;
    DFSHelper(start, visited, result);
    return result;
}

bool graphBase :: isBipartite() const {
    std::vector<int> color(vertexCount() + 1, -1);
    std:: queue<int> q;
    for(int i = 1; i<= vertexCount(); i++){
        if(color[i] == -1){
            color[i] = 0;
            q.push(i);
            while(!q.empty()){
                int cur = q.front();
                q.pop();
                for(const auto& edge : adj[cur-1]){
                    int neighbor = edge.first;
                    if(color[neighbor] == -1){
                        color[neighbor] = 1 - color[cur];
                        q.push(neighbor);
                    }
                    else if(color[neighbor] == color[cur]) return false;
                }
            }
        }
    }
    return true;
}

std::vector<long long> graphBase :: dijkstra(int source) const {
    if(!isValidVertex(source)) {
        throw std::invalid_argument("Source is not a valid Vertex");
    }
    else if(negEdgeCounter > 0){
        throw std::invalid_argument("The graph should not contain Negative Edges");
    }
    std::vector<long long> distance( vertexCount() +1, std::numeric_limits<long long>::max());
    distance[source] = 0;

    std:: priority_queue<std::pair<long long,int>> pq;
    pq.push({0, source});

    while(!pq.empty()){
        long long currentDistance = -pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if(currentDistance > distance[u]) continue;

        for(const auto& edge : adj[u-1]){
            int v = edge.first;
            int weight = edge.second;
            if(distance[u] > LLONG_MAX - weight) {
                throw std::overflow_error("Shortest Path distance cannot exceed long long range");
            }
            if(distance[v] > distance[u] + weight){
                distance[v] = distance[u] + weight;
                pq.push({-distance[v],v});
            }
        }
    }
    return distance;
}

std::vector<long long> graphBase :: bellmanFord(int source) const {
    if(!isValidVertex(source)){
        throw std::invalid_argument("Source is not a valid vertex");
    }
    const long long INF = std::numeric_limits<long long>::max();

    std::vector<long long> distance(vertexCount() + 1, INF);

    distance[source] = 0;

    for(int i = 1; i < vertexCount(); i++){
        bool updated = false;

        for(int u = 1; u<= vertexCount(); u++){
            if(distance[u] == INF){
                continue;
            }
            for(const auto& edge : adj[u-1]){
                int v = edge.first;
                long long weight = edge.second;
                if(weight > 0 && distance[u] > LLONG_MAX - weight) continue;
                if(weight < 0 && distance[u] < LLONG_MIN - weight) continue;
                long long newDistance = distance[u] + weight;

                if(newDistance < distance[v]){
                    distance[v] = newDistance;
                    updated = true;
                }
            }
        }
        if(!updated){
            break;
        }
    }
    for(int u = 1; u<= vertexCount(); u++){
        if(distance[u] == INF){
            continue;
        }
        for(const auto& edge : adj[u-1]){
            int v = edge.first;
            int weight = edge.second;

            if(weight > 0 && distance[u] > LLONG_MAX - weight) continue;
            if(weight < 0 && distance[u] < LLONG_MIN - weight) continue;

            if(distance[u] + weight < distance[v]){
                throw std::invalid_argument("Graph contains a reachable negative-weight cycle");
            }
        }
    }
    return distance;
}