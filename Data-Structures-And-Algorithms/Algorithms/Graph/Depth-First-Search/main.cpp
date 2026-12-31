#include <iostream>

#include "depth_first_search.cpp"


void printSearch(std::unordered_map<int, std::unordered_set<int>>& graph,
    const int startNode, const int goalNode) {
    std::unordered_set<int> visited;
    std::cout << startNode << " -> " << goalNode << ": " <<
        depthFirstSearch(graph, visited, startNode, goalNode) << std::endl;
}

int main() {
    // directed graph
    std::unordered_map<int, std::unordered_set<int>> graph = {
        {0, {1, 2, 3}},
        {1, {4, 5}},
        {2, {5, 6}},
        {3, {7}},
        {4, {8}},
        {5, {8, 9}},
        {6, {2, 10}},
        {7, {3, 11}},
        {8, {12}},
        {9, {9, 12}},
        {10, {0}},
        {11, {}},
        {12, {13}},
        {13, {}},
        {14, {15}},
        {15, {16}},
        {16, {14, 13}}, 
        {17, {}}
    };

    // reachable
    printSearch(graph, 0, 13);
    printSearch(graph, 0, 11);
    printSearch(graph, 6, 1);
    printSearch(graph, 14, 13);
    printSearch(graph, 17, 17);

    // not reachable
    printSearch(graph, 13, 0);
    printSearch(graph, 0, 14);
    printSearch(graph, 0, 17);
    printSearch(graph, 3, 5);

    return 0;
}
