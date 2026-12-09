#include "project/graph.h"

#include <algorithm>
#include <limits>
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
    return adjacency_.emplace(vertex, std::unordered_map<Vertex, int>{}).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);
    return adjacency_.at(from).emplace(to, weight).second;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (adjacency_.erase(vertex) == 0) {
        return false;
    }
    for (auto& [_, neighbors] : adjacency_) {
        neighbors.erase(vertex);
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    const auto source = adjacency_.find(from);
    return source != adjacency_.end() && source->second.erase(to) != 0;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    const auto source = adjacency_.find(from);
    return source != adjacency_.end() && source->second.find(to) != source->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    std::vector<Vertex> result;
    const auto found = adjacency_.find(vertex);
    if (found != adjacency_.end()) {
        result.reserve(found->second.size());
        for (const auto& [neighbor, _] : found->second) {
            result.push_back(neighbor);
        }
        std::sort(result.begin(), result.end());
    }
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    const auto source = adjacency_.find(from);
    if (source == adjacency_.end()) {
        return 0;
    }
    const auto edge = source->second.find(to);
    return edge == source->second.end() ? 0 : edge->second;
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    if (!containsVertex(vertex)) {
        return 0;
    }
    std::size_t degree = 0;
    for (const auto& [_, neighbors] : adjacency_) {
        degree += neighbors.count(vertex);
    }
    return degree;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    const auto found = adjacency_.find(vertex);
    return found == adjacency_.end() ? 0 : found->second.size();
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
    std::vector<Vertex> result;
    if (!containsVertex(start)) {
        return result;
    }

    std::unordered_set<Vertex> visited{start};
    std::queue<Vertex> pending;
    pending.push(start);
    while (!pending.empty()) {
        const Vertex current = pending.front();
        pending.pop();
        result.push_back(current);
        for (const auto& neighbor : neighbors(current)) {
            if (visited.insert(neighbor).second) {
                pending.push(neighbor);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    std::unordered_map<Vertex, bool> visited;
    return dfsVisit(start, visited);
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }
    const auto reachable = bfs(from);
    return std::find(reachable.begin(), reachable.end(), to) != reachable.end();
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }
    if (from == to) {
        return {from};
    }

    const auto orderedVertices = vertices();
    const auto orderedEdges = edges();
    const auto infinity = std::numeric_limits<long long>::max();
    std::unordered_map<Vertex, long long> distance;
    std::unordered_map<Vertex, Vertex> predecessor;
    for (const auto& vertex : orderedVertices) {
        distance.emplace(vertex, infinity);
    }
    distance[from] = 0;

    for (std::size_t i = 1; i < orderedVertices.size(); ++i) {
        bool changed = false;
        for (const auto& [source, destination] : orderedEdges) {
            if (distance[source] == infinity) {
                continue;
            }
            const long long candidate =
                distance[source] + static_cast<long long>(weight(source, destination));
            if (candidate < distance[destination]) {
                distance[destination] = candidate;
                predecessor[destination] = source;
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }

    for (const auto& [source, destination] : orderedEdges) {
        if (distance[source] != infinity &&
            distance[source] + static_cast<long long>(weight(source, destination)) <
                distance[destination] &&
            hasPath(destination, to)) {
            throw std::domain_error("Shortest path is undefined due to a reachable negative cycle");
        }
    }
    if (distance[to] == infinity) {
        return {};
    }

    std::vector<Vertex> path;
    for (Vertex current = to; current != from; current = predecessor.at(current)) {
        path.push_back(current);
    }
    path.push_back(from);
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    std::vector<std::vector<Vertex>> result;
    std::unordered_map<Vertex, bool> visited;
    std::vector<Vertex> finishOrder = topologicalOrder();
    Graph reversed = transpose();

    for (auto vertex = finishOrder.rbegin(); vertex != finishOrder.rend(); ++vertex) {
        if (visited[*vertex]) {
            continue;
        }
        auto component = reversed.dfsVisit(*vertex, visited);
        std::sort(component.begin(), component.end());
        result.push_back(std::move(component));
    }
    std::sort(result.begin(), result.end());
    return result;
}

bool Graph::isStronglyConnected() const {
    return vertexCount() != 0 && stronglyConnectedComponents().size() == 1;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    std::vector<Vertex> result;
    if (!containsVertex(vertex) || visited[vertex]) {
        return result;
    }
    visited[vertex] = true;
    result.push_back(vertex);
    for (const auto& neighbor : neighbors(vertex)) {
        auto descendants = dfsVisit(neighbor, visited);
        result.insert(result.end(), descendants.begin(), descendants.end());
    }
    return result;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    std::vector<Vertex> result;
    std::unordered_map<Vertex, bool> visited;
    std::function<void(const Vertex&)> visit = [&](const Vertex& vertex) {
        if (visited[vertex]) {
            return;
        }
        visited[vertex] = true;
        for (const auto& neighbor : neighbors(vertex)) {
            visit(neighbor);
        }
        result.push_back(vertex);
    };
    for (const auto& vertex : vertices()) {
        visit(vertex);
    }
    return result;
}

Graph Graph::transpose() const {
    Graph result;
    for (const auto& vertex : vertices()) {
        result.addVertex(vertex);
    }
    for (const auto& [from, to] : edges()) {
        result.addEdge(to, from, weight(from, to));
    }
    return result;
}
