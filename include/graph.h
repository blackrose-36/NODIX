
#ifndef GRAPH_H
#define GRAPH_H

class Graph
{
private:
    int adjacencyList[9][8];
    int degree[9];

    void addEdge(int position1, int position2);

public:
    void initializeGraph();
    bool areConnected(int position1, int position2) const;
};

#endif
