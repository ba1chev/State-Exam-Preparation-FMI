#include <iostream>

#include "binary_search.cpp"


void printSearchResult(const std::vector<int>& data, const int target) {
    const int index = binarySearch(data, target);

    std::cout << target << ": ";
    if (index == -1) {
        std::cout << "not found" << std::endl;
    } else {
        std::cout << "found at index " << index << std::endl;
    }
}

int main() {
    const std::vector<int> data = {-5, 0, 1, 3, 15, 42, 101};

    printSearchResult(data, -5);
    printSearchResult(data, 3);
    printSearchResult(data, 101);

    printSearchResult(data, -10);
    printSearchResult(data, 7);
    printSearchResult(data, 200);

    const std::vector<int> emptyData = {};
    printSearchResult(emptyData, 1);

    return 0;
}
