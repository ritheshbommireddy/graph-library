#ifndef WEIGHTED_GRAPH_H
#define WEIGHTED_GRAPH_H

#include "./graphBase.h"

struct MSTResult  {
    std::vector<std::pair<int,int>> edges;
    long long totalWeight = 0;
};

class weightedGraph : public graphBase{
    protected:
        std::vector<int> degree{0};
    public:
        void addEdge(int u, int v, int weight);
        int addVertex() override;
        int getDegree(int vertex) const;
        MSTResult minimumSpanningTree() const;
};

#endif