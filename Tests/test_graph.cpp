
#include <iostream>
#include "graph.h"

using namespace std;

int main()
{
    Graph graph;

    graph.initializeGraph();

    cout << "===== NODIX GRAPH TESTING =====\n\n";

    cout << "Test 1 (0, 4): ";
    cout << (graph.areConnected(0, 4) ? "PASS" : "FAIL") << endl;

    cout << "Test 2 (0, 2): ";
    cout << (!graph.areConnected(0, 2) ? "PASS" : "FAIL") << endl;

    cout << "Test 3 (1, 4): ";
    cout << (graph.areConnected(1, 4) ? "PASS" : "FAIL") << endl;

    cout << "Test 4 (2, 6): ";
    cout << (!graph.areConnected(2, 6) ? "PASS" : "FAIL") << endl;

    cout << "Test 5 (-1, 4): ";
    cout << (!graph.areConnected(-1, 4) ? "PASS" : "FAIL") << endl;

    cout << "Test 6 (8, 5): ";
    cout << (graph.areConnected(8, 5) ? "PASS" : "FAIL") << endl;

    return 0;
}
