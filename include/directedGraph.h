#ifndef DIRECTED_GRAPH_H
#define DIRECTED_GRAPH_H
#include "./graphBase.h"

class directedGraph : public graphBase{
    protected:
        std::vector<int> inDegree{0}, outDegree{0};
    public:
        void addEdge(int u, int v);
        int addVertex() override;
        int getIndegree(int vertex) const;
        int getOutdegree(int vertex) const;
        std::vector<int> topologicalSort() const;
        bool isBipartite() const override;
};

#endif
