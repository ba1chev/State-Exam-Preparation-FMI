#include <algorithm>
#include <queue>
#include <vector>
#include <unordered_map>
#include <unordered_set>


struct Edge {
public:
    int from = 0;
    int to = 0;
    int weight = 0;

    Edge() = default;

    Edge(const int from, const int to,
        const int weight) {
        this->from = from;
        this->to = to;
        this->weight = weight;
    }
};

class UnionFind {
private:
    std::vector<int> parents;
    std::vector<int> sizes;

    int getUpdateParent(const int node) {
        if (this->parents[node] == node) {
            return node;
        }
        return this->parents[node] = 
            this->getUpdateParent(this->parents[node]);
    }

public:
    UnionFind(const int countOfNodes): parents(countOfNodes), sizes(countOfNodes) {
        for (size_t i = 0; i < countOfNodes; i++) {
            this->parents[i] = i;
            this->sizes[i] = 1;
        }
    }

    bool areInOneCluster(const int left, const int right) {
        return this->getUpdateParent(left) == 
            this->getUpdateParent(right);
    }


    void unionTwoClusters(const int left, const int right) {
        const int leftParent = this->getUpdateParent(left);
        const int rightParent = this->getUpdateParent(right);

        if (leftParent == rightParent) {
            return;
        }

        if (this->sizes[leftParent] < this->sizes[rightParent]) {
            this->parents[leftParent] = rightParent;
            this->sizes[rightParent] += this->sizes[leftParent];
        } else {
            this->parents[rightParent] = leftParent;
            this->sizes[leftParent] += this->sizes[rightParent];
        }
    }
};

bool sortingPredicate(const Edge& left, const Edge& right) {
    return left.weight < right.weight;
}

std::vector<Edge> kruskal(std::vector<Edge>& graph, const int countOfNodes) {
    std::sort(graph.begin(), graph.end(), sortingPredicate);
    UnionFind uf(countOfNodes);
    std::vector<Edge> mst;

    for (size_t i = 0; i < graph.size(); i++) {
        if (uf.areInOneCluster(graph[i].from, graph[i].to)) {
            continue;
        }
        uf.unionTwoClusters(graph[i].from, graph[i].to);
        mst.push_back(graph[i]);

        if (mst.size() == countOfNodes - 1) {
            break;
        }
    }

    return mst;
}