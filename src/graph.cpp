
#include "graph.h"

// Add a connection between two positions
void Graph::addEdge(int position1, int position2)
{
    // Connect position1 to position2
    adjacencyList[position1][degree[position1]] = position2;
    degree[position1]++;

    // Connect position2 to position1
    adjacencyList[position2][degree[position2]] = position1;
    degree[position2]++;
}


// Initialize all board connections
void Graph::initializeGraph()
{
    // Initially, all positions have zero connections
    for (int i = 0; i < 9; i++)
    {
        degree[i] = 0;
    }

    // Horizontal connections
    addEdge(0, 1);
    addEdge(1, 2);

    addEdge(3, 4);
    addEdge(4, 5);

    addEdge(6, 7);
    addEdge(7, 8);

    // Vertical connections
    addEdge(0, 3);
    addEdge(3, 6);

    addEdge(1, 4);
    addEdge(4, 7);

    addEdge(2, 5);
    addEdge(5, 8);

    // Diagonal connections
    addEdge(0, 4);
    addEdge(4, 8);

    addEdge(2, 4);
    addEdge(4, 6);
}


// Check whether two positions are directly connected
bool Graph::areConnected(int position1, int position2) const
{
    // Validate positions
    if (position1 < 0 || position1 > 8 ||
        position2 < 0 || position2 > 8)
    {
        return false;
    }

    // Search for position2 in position1's adjacency list
    for (int i = 0; i < degree[position1]; i++)
    {
        if (adjacencyList[position1][i] == position2)
        {
            return true;
        }
    }

    return false;
}
