#pragma once

#include <vector>


class UnionFind {
private:
    std::vector<int> groupRepresentatives;
    std::vector<int> groupSizes;

    int getUpdateRepresentative(const int node);

public:
    UnionFind(const size_t countOfNodes);

    bool areInOneGroup(const int leftNode, const int rightNode);
    void unionTwoGroups(const int leftNode, const int rightNode);
};