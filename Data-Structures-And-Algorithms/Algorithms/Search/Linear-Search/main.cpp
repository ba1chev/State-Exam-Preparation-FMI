#include <iostream>

#include "linear_search.cpp"


void printSearchResult(const std::vector<int>& data, const int target) {
    const int index = linearSearch(data, target);

    std::cout << target << ": ";
    if (index == -1) {
        std::cout << "not found" << std::endl;
    } else {
        std::cout << "found at index " << index << std::endl;
    }
}

int main() {
    // the data does not need to be sorted
    const std::vector<int> data = {15, -5, 3, 101, 3, 0, 42};

    // existing elements: first, repeated and last
    printSearchResult(data, 15);
    printSearchResult(data, 3);
    printSearchResult(data, 42);

    // missing element
    printSearchResult(data, 7);

    // empty data
    const std::vector<int> emptyData = {};
    printSearchResult(emptyData, 1);

    return 0;
}
