#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "project/graph.h"

#include <algorithm>
#include <vector>

TEST_CASE("Graph starts empty") {
    Graph graph;
    REQUIRE(graph.empty());
    REQUIRE(graph.vertexCount() == 0u);
    REQUIRE(graph.edgeCount() == 0u);
}

TEST_CASE("Graph can add vertices and weighted edges") {
    Graph graph;
    REQUIRE(graph.addVertex("A"));
    REQUIRE(graph.addVertex("B"));
    REQUIRE(graph.addVertex("C"));
    REQUIRE(graph.addEdge("A", "B", 4));
    REQUIRE(graph.addEdge("A", "C", 2));

    REQUIRE(graph.containsVertex("A"));
    REQUIRE(graph.containsEdge("A", "B"));
    REQUIRE(graph.weight("A", "B") == 4);
    REQUIRE(graph.outDegree("A") == 2u);
    REQUIRE(graph.inDegree("B") == 1u);
    REQUIRE(graph.vertexCount() == 3u);
    REQUIRE(graph.edgeCount() == 2u);
}

TEST_CASE("Graph rejects duplicate vertices and duplicate edges") {
    Graph graph;
    REQUIRE(graph.addVertex("A"));
    REQUIRE_FALSE(graph.addVertex("A"));
    REQUIRE(graph.addEdge("A", "B", 1));
    REQUIRE_FALSE(graph.addEdge("A", "B", 9));
    REQUIRE(graph.edgeCount() == 1u);
}

TEST_CASE("Graph removal cleans up incident edges") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B", 2);
    graph.addEdge("B", "C", 3);

    REQUIRE(graph.removeVertex("B"));
    REQUIRE_FALSE(graph.containsVertex("B"));
    REQUIRE_FALSE(graph.containsEdge("A", "B"));
    REQUIRE_FALSE(graph.containsEdge("B", "C"));
    REQUIRE(graph.vertexCount() == 2u);
    REQUIRE(graph.edgeCount() == 0u);
}

TEST_CASE("Neighbors and vertex listing are correct") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B", 1);
    graph.addEdge("A", "C", 2);

    auto neighbors = graph.neighbors("A");
    REQUIRE(neighbors.size() == 2u);
    REQUIRE(std::count(neighbors.begin(), neighbors.end(), "B") == 1);
    REQUIRE(std::count(neighbors.begin(), neighbors.end(), "C") == 1);
    REQUIRE(graph.vertices() == std::vector<std::string>({"A", "B", "C"}));
}

TEST_CASE("BFS covers reachable vertices") {
    Graph graph;
    for (const auto& name : {"A", "B", "C", "D", "E"}) {
        graph.addVertex(name);
    }
    graph.addEdge("A", "B");
    graph.addEdge("A", "C");
    graph.addEdge("B", "D");
    graph.addEdge("C", "E");

    auto visited = graph.bfs("A");
    REQUIRE_FALSE(visited.empty());
    REQUIRE(std::find(visited.begin(), visited.end(), "A") != visited.end());
    REQUIRE(std::find(visited.begin(), visited.end(), "D") != visited.end());
    REQUIRE(std::find(visited.begin(), visited.end(), "E") != visited.end());
}

TEST_CASE("DFS covers reachable vertices") {
    Graph graph;
    for (const auto& name : {"A", "B", "C", "D"}) {
        graph.addVertex(name);
    }
    graph.addEdge("A", "B");
    graph.addEdge("A", "C");
    graph.addEdge("B", "D");

    auto visited = graph.dfs("A");
    REQUIRE_FALSE(visited.empty());
    REQUIRE(std::find(visited.begin(), visited.end(), "D") != visited.end());
    REQUIRE(std::find(visited.begin(), visited.end(), "C") != visited.end());
}

TEST_CASE("Graph detects paths and shortest routes") {
    Graph graph;
    for (const auto& name : {"A", "B", "C", "D"}) {
        graph.addVertex(name);
    }
    graph.addEdge("A", "B", 1);
    graph.addEdge("A", "C", 5);
    graph.addEdge("B", "D", 2);
    graph.addEdge("C", "D", 1);

    REQUIRE(graph.hasPath("A", "D"));
    REQUIRE_FALSE(graph.hasPath("D", "A"));

    auto path = graph.shortestPath("A", "D");
    REQUIRE_FALSE(path.empty());
    REQUIRE(path.front() == "A");
    REQUIRE(path.back() == "D");
    REQUIRE((path.size() == 2u || path.size() == 3u));
}

TEST_CASE("Shortest path minimizes total edge weight") {
    Graph graph;
    graph.addEdge("A", "B", 6);
    graph.addEdge("A", "C", 2);
    graph.addEdge("C", "B", -4);
    graph.addEdge("B", "D", 1);
    graph.addEdge("C", "D", 5);

    REQUIRE(graph.shortestPath("A", "D") == std::vector<std::string>({"A", "C", "B", "D"}));
}

TEST_CASE("Graph finds strongly connected components") {
    Graph graph;
    for (const auto& name : {"A", "B", "C", "D", "E"}) {
        graph.addVertex(name);
    }
    graph.addEdge("A", "B");
    graph.addEdge("B", "C");
    graph.addEdge("C", "A");
    graph.addEdge("C", "D");
    graph.addEdge("D", "E");
    graph.addEdge("E", "D");

    auto sccs = graph.stronglyConnectedComponents();
    REQUIRE_FALSE(sccs.empty());
    REQUIRE((sccs.size() == 2u || sccs.size() == 3u));
    REQUIRE(graph.isStronglyConnected() == false);
}

TEST_CASE("Strongly connected components contain the exact mutually reachable groups") {
    Graph graph;
    graph.addEdge("A", "B");
    graph.addEdge("B", "A");
    graph.addVertex("C");

    REQUIRE(graph.stronglyConnectedComponents() ==
            std::vector<std::vector<std::string>>({{"A", "B"}, {"C"}}));
    REQUIRE_FALSE(graph.isStronglyConnected());
}

TEST_CASE("Graph reports disconnected nodes correctly") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B");

    REQUIRE_FALSE(graph.hasPath("A", "C"));
    REQUIRE(graph.shortestPath("A", "C").empty());
    REQUIRE_FALSE(graph.removeEdge("A", "C"));
    REQUIRE_FALSE(graph.removeVertex("Z"));
}

TEST_CASE("Graph edge and vertex queries handle missing values") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");

    REQUIRE_FALSE(graph.containsEdge("A", "Z"));
    REQUIRE_FALSE(graph.containsVertex("Z"));
    REQUIRE((graph.weight("A", "B") == 0 || !graph.containsEdge("A", "B")));
    REQUIRE(graph.inDegree("Z") == 0u);
    REQUIRE(graph.outDegree("Z") == 0u);
}
