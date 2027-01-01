#include <iostream>

#include "upper_bound.cpp"


void printUpperBound(const std::vector<int>& data, const int target) {
    const int index = upperBound(data, target);

    std::cout << target << ": ";
    if (index == static_cast<int>(data.size())) {
        std::cout << "no element > " << target << std::endl;
    } else {
        std::cout << "first element > " << target << " is " << data[index]
            << " at index " << index << std::endl;
    }
}

int main() {
    // the data must be sorted in increasing order
    const std::vector<int> data = {-5, 1, 3, 3, 3, 15, 42};

    // existing elements: first, repeated and last
    printUpperBound(data, -5);
    printUpperBound(data, 3);
    printUpperBound(data, 42);

    // missing elements: smaller than all, between two and bigger than all
    printUpperBound(data, -10);
    printUpperBound(data, 7);
    printUpperBound(data, 100);

    // empty data
    const std::vector<int> emptyData = {};
    printUpperBound(emptyData, 1);

    return 0;
}
