#ifndef GRAPH_BASE_H
#define GRAPH_BASE_H

#include <vector>
#include <utility>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <queue>
#include <limits>
#include <functional>
#include <climits>

struct BFSResult {
    std::vector<int> order;
    std::vector<int> distances;
    std::vector<int> parents;
};

class graphBase{
    protected:
        std::vector<std::vector<std::pair<int,int>>> adj;
        int negEdgeCounter = 0;

    public: 
        virtual ~graphBase() = default;

        virtual int addVertex();
        int vertexCount() const;
        bool isValidVertex(int id) const;
        bool isNeighbour(int a, int b) const;
        BFSResult BFS(int start) const;
        void DFSHelper(int current, std::vector<bool>& visited, std::vector<int>& result) const;
        std::vector<int> DFS(int start) const;
        virtual bool isBipartite() const;
        std::vector<long long> dijkstra(int source) const;
        std::vector<long long> bellmanFord(int source) const;      
};
#endif