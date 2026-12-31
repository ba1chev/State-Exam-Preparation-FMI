#include <iostream>

#include "dijkstra.cpp"


int main() {
    // directed weighted graph
    const int countOfNodes = 8;
    std::unordered_map<int, std::vector<Edge>> graph = {
        {0, {{1, 4}, {2, 1}}},
        {1, {{3, 1}}},
        {2, {{1, 2}, {3, 7}}},
        {3, {{4, 3}, {6, 10}}},
        {4, {{0, 2}, {6, 2}}},
        {5, {{3, 1}}},
        {6, {{7, 0}}},
        {7, {}}
    };

    const int startNode = 0;
    const std::vector<int> distances = dijkstra(graph, startNode, countOfNodes);
    for (size_t i = 0; i < distances.size(); i++) {
        std::cout << startNode << " -> " << i << ": ";
        if (distances[i] == INT_MAX) {
            std::cout << "unreachable" << std::endl;
        } else {
            std::cout << distances[i] << std::endl;
        }
    }

    return 0;
}
