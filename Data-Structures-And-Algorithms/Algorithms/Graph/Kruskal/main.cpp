#include <iostream>

#include "kruskal.cpp"


void printMst(std::vector<Edge>& graph, const int countOfNodes) {
    const std::vector<Edge> mst = kruskal(graph, countOfNodes);
    int totalWeight = 0;
    for (const Edge& edge: mst) {
        std::cout << edge.from << " - " << edge.to << ": " << 
            edge.weight << std::endl;
        totalWeight += edge.weight;
    }
    std::cout << "total weight: " << totalWeight << std::endl;
}

int main() {
    // undirected connected graph with cycles
    std::vector<Edge> graph = {
        {0, 1, 4}, {0, 7, 8}, {1, 2, 8}, {1, 7, 11},
        {2, 3, 7}, {2, 5, 4}, {2, 8, 2}, {3, 4, 9},
        {3, 5, 14}, {4, 5, 10}, {5, 6, 2}, {6, 7, 1},
        {6, 8, 6}, {7, 8, 7}
    };
    std::cout << "===== connected graph =====" << std::endl;
    printMst(graph, 9);

    // two components, node 5 is isolated
    std::vector<Edge> disconnected = {
        {0, 1, 3}, {1, 2, 1}, {0, 2, 2}, {3, 4, 5}
    };
    std::cout << "===== disconnected graph =====" << std::endl;
    printMst(disconnected, 6);

    return 0;
}
