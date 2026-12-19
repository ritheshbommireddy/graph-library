#ifndef WEIGHTED_DIRECTED_GRAPH_H
#define WEIGHTED_DIRECTED_GRAPH_H

#include "./graphBase.h"

class WeightedDirected : public graphBase{
    protected:
        std::vector<int> inDegree{0}, outDegree{0};
    public:
        void addEdge(int u, int v, int weight);
        int addVertex() override;
        int getIndegree(int vertex) const;
        int getOutdegree(int vertex) const;
        bool isBipartite() const override;
    };

#endif