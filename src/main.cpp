#include <iostream>
#include <string>

#include "project/graph.h"

int main() {
    Graph graph;
    for (const auto& vertex : {"A", "B", "C", "D", "E"}) {
        graph.addVertex(vertex);
    }

    graph.addEdge("A", "B", 2);
    graph.addEdge("B", "C", 3);
    graph.addEdge("C", "A", 1);
    graph.addEdge("C", "D", 4);
    graph.addEdge("D", "E", 5);
    graph.addEdge("E", "D", 6);

    std::cout << "Vertices: ";
    for (const auto& v : graph.vertices()) {
        std::cout << v << ' ';
    }
    std::cout << "\n";

    std::cout << "BFS from A: ";
    for (const auto& v : graph.bfs("A")) {
        std::cout << v << ' ';
    }
    std::cout << "\n";

    std::cout << "DFS from A: ";
    for (const auto& v : graph.dfs("A")) {
        std::cout << v << ' ';
    }
    std::cout << "\n";

    std::cout << "Strongly connected components: " << graph.stronglyConnectedComponents().size() << "\n";
    return 0;
}
