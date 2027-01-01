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
    const std::vector<int> data = {-5, 1, 3, 3, 3, 15, 42};

    printLowerBound(data, -5);
    printLowerBound(data, 3);
    printLowerBound(data, 42);

    printLowerBound(data, -10);
    printLowerBound(data, 7);
    printLowerBound(data, 100);

    const std::vector<int> emptyData = {};
    printLowerBound(emptyData, 1);

    return 0;
}
