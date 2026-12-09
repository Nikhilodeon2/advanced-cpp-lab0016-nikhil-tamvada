#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Graph {
public:
    using Vertex = std::string;
    using AdjList = std::unordered_map<Vertex, std::unordered_map<Vertex, int>>;

    Graph();

    bool empty() const noexcept;
    std::size_t vertexCount() const noexcept;
    std::size_t edgeCount() const noexcept;

    bool addVertex(const Vertex& vertex);
    bool addEdge(const Vertex& from, const Vertex& to, int weight = 1);
    bool removeVertex(const Vertex& vertex);
    bool removeEdge(const Vertex& from, const Vertex& to);

    bool containsVertex(const Vertex& vertex) const;
    bool containsEdge(const Vertex& from, const Vertex& to) const;
    std::vector<Vertex> neighbors(const Vertex& vertex) const;
    int weight(const Vertex& from, const Vertex& to) const;
    std::size_t inDegree(const Vertex& vertex) const;
    std::size_t outDegree(const Vertex& vertex) const;

    std::vector<Vertex> vertices() const;
    std::vector<std::pair<Vertex, Vertex>> edges() const;

    std::vector<Vertex> bfs(const Vertex& start) const;
    std::vector<Vertex> dfs(const Vertex& start) const;
    bool hasPath(const Vertex& from, const Vertex& to) const;
    std::vector<Vertex> shortestPath(const Vertex& from, const Vertex& to) const;
    std::vector<std::vector<Vertex>> stronglyConnectedComponents() const;
    bool isStronglyConnected() const;

private:
    AdjList adjacency_;
    std::vector<Vertex> dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const;
    std::vector<Vertex> topologicalOrder() const;
    Graph transpose() const;
};
