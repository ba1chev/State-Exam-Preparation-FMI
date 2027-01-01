#include "union_find.h"

#include <iostream>


int main() {
    UnionFind uf(10);
    uf.unionTwoGroups(1, 2);
    uf.unionTwoGroups(1, 3);

    for (size_t i = 0; i < 10; i++) {
        for (size_t j = 0; j < 10; j++) {
            if (uf.areInOneGroup(i, j)) {
                std::cout << "[" << i << "," << j 
                    << "] are in one group" << std::endl;
            } else {
                std::cout << "[" << i << "," << j 
                    << "] are not in one group" << std::endl;
            }
        }
    }

    return 0;
}