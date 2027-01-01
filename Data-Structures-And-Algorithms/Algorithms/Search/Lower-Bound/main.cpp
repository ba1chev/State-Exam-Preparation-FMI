#include <iostream>

#include "lower_bound.cpp"


void printLowerBound(const std::vector<int>& data, const int target) {
    const int index = lowerBound(data, target);

    std::cout << target << ": ";
    if (index == static_cast<int>(data.size())) {
        std::cout << "no element >= " << target << std::endl;
    } else {
        std::cout << "first element >= " << target << " is " << data[index]
            << " at index " << index << std::endl;
    }
}

int main() {
    // the data must be sorted in increasing order
    const std::vector<int> data = {-5, 1, 3, 3, 3, 15, 42};

    // existing elements: first, repeated and last
    printLowerBound(data, -5);
    printLowerBound(data, 3);
    printLowerBound(data, 42);

    // missing elements: smaller than all, between two and bigger than all
    printLowerBound(data, -10);
    printLowerBound(data, 7);
    printLowerBound(data, 100);

    // empty data
    const std::vector<int> emptyData = {};
    printLowerBound(emptyData, 1);

    return 0;
}
