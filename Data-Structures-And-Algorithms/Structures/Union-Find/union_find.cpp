#include "union_find.h"


int UnionFind::getUpdateRepresentative(const int node) {
    if (this->groupRepresentatives[node] == node) {
        return node;
    } else {
        this->groupRepresentatives[node] = 
            this->getUpdateRepresentative(
                this->groupRepresentatives[node]);
        return this->groupRepresentatives[node];
    }
}

UnionFind::UnionFind(const size_t countOfNodes):
    groupRepresentatives(countOfNodes), groupSizes(countOfNodes) {
    for (size_t i = 0; i < countOfNodes; i++) {
        this->groupRepresentatives[i] = i;
        this->groupSizes[i] = 1;
    }
}

bool UnionFind::areInOneGroup(const int leftNode, const int rightNode) {
    return this->getUpdateRepresentative(leftNode) ==
        this->getUpdateRepresentative(rightNode);
}

void UnionFind::unionTwoGroups(const int leftNode, const int rightNode) {
    int leftRepresentativeNode = this->getUpdateRepresentative(leftNode);
    int rightRepresentativeNode = this->getUpdateRepresentative(rightNode);
    if (leftRepresentativeNode == rightRepresentativeNode) {
        return;
    }

    if (this->groupSizes[leftRepresentativeNode] > 
        this->groupSizes[rightRepresentativeNode]) {
        this->groupSizes[leftRepresentativeNode] += 
            this->groupSizes[rightRepresentativeNode];
        this->groupRepresentatives[rightRepresentativeNode] = 
            leftRepresentativeNode;
    } else {
        this->groupSizes[rightRepresentativeNode] += 
            this->groupSizes[leftRepresentativeNode];
        this->groupRepresentatives[leftRepresentativeNode] = 
            rightRepresentativeNode;
    }
}