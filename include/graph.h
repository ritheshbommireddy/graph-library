#ifndef GRAPH_H
#define GRAPH_H

#include "./graphBase.h"

class graph : public graphBase{
    protected:
        std::vector<int> degree{0};
    public:
        void addEdge(int u, int v);
        int addVertex() override;
        int getDegree(int vertex) const;
        std::vector<std::vector<int>> connectedComponenets() const;
};

#endif