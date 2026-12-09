#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    (void)vertex;
    throw std::logic_error("Student implementation required: addVertex");
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    (void)from;
    (void)to;
    (void)weight;
    throw std::logic_error("Student implementation required: addEdge");
}

bool Graph::removeVertex(const Vertex& vertex) {
    (void)vertex;
    throw std::logic_error("Student implementation required: removeVertex");
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    (void)from;
    (void)to;
    throw std::logic_error("Student implementation required: removeEdge");
}

bool Graph::containsVertex(const Vertex& vertex) const {
    (void)vertex;
    throw std::logic_error("Student implementation required: containsVertex");
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    (void)from;
    (void)to;
    throw std::logic_error("Student implementation required: containsEdge");
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    (void)vertex;
    throw std::logic_error("Student implementation required: neighbors");
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    (void)from;
    (void)to;
    throw std::logic_error("Student implementation required: weight");
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    (void)vertex;
    throw std::logic_error("Student implementation required: inDegree");
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    (void)vertex;
    throw std::logic_error("Student implementation required: outDegree");
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    (void)start;
    throw std::logic_error("Student implementation required: bfs");
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    (void)start;
    throw std::logic_error("Student implementation required: dfs");
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    (void)from;
    (void)to;
    throw std::logic_error("Student implementation required: hasPath");
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    (void)from;
    (void)to;
    throw std::logic_error("Student implementation required: shortestPath");
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    throw std::logic_error("Student implementation required: stronglyConnectedComponents");
}

bool Graph::isStronglyConnected() const {
    throw std::logic_error("Student implementation required: isStronglyConnected");
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    (void)vertex;
    (void)visited;
    throw std::logic_error("Student implementation required: dfsVisit");
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    throw std::logic_error("Student implementation required: topologicalOrder");
}

Graph Graph::transpose() const {
    throw std::logic_error("Student implementation required: transpose");
}
