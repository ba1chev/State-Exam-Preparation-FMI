#include <unordered_map>
#include <unordered_set>


bool depthFirstSearch(std::unordered_map<int, std::unordered_set<int>>& graph,
    std::unordered_set<int>& visited, const int currentNode, const int goalNode) {
    if (currentNode == goalNode) {
        return true;
    }

    visited.insert(currentNode);
    for (const int& currentChildNode: graph[currentNode]) {
        if (visited.find(currentChildNode) == visited.end()) {
            if (depthFirstSearch(graph, visited, 
                    currentChildNode, goalNode)) {
                return true;
            }
        }
    }

    return false;
}