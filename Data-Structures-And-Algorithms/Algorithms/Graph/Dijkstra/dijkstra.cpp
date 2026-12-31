#include <climits>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>


struct Node {
public:
    int node = 0;
    int distance = 0;

    Node(const int node, const int distance) {
        this->node = node;
        this->distance = distance;
    }

    bool operator < (const Node& other) const {
        return this->distance > other.distance;
    }
};

struct Edge {
public:
    int to = 0;
    int weight = 0;

    Edge(const int to, const int weight) {
        this->to = to;
        this->weight = weight;
    }
};

std::vector<int> dijkstra(std::unordered_map<int, std::vector<Edge>>& graph, 
    const int startNode, const int countOfNodes) {
    std::priority_queue<Node> pq;
    std::unordered_set<int> visited;
    std::vector<int> distances(countOfNodes, INT_MAX);

    distances[startNode] = 0;
    pq.push(Node(startNode, 0));
    
    while (!pq.empty()) {
        const Node currentNode = pq.top();
        pq.pop();

        if (visited.find(currentNode.node) != visited.end()) {
            continue;
        }

        visited.insert(currentNode.node);
        for (const Edge& currentChildNode: graph[currentNode.node]) {
            int newDistance = currentNode.distance + currentChildNode.weight;

            if (newDistance < distances[currentChildNode.to]) {
                distances[currentChildNode.to] = newDistance;
                pq.push(Node(currentChildNode.to, newDistance));
            }
        }
    }
    
    return distances;
}