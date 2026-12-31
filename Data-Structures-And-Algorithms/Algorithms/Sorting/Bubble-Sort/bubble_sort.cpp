#include <vector>
#include <iostream>


template <class T>
void bubbleSortIncreasing(std::vector<T>& data) {
    for (size_t i = 0; i + 1 < data.size(); i++) {
        for (size_t j = 0; j < data.size() - i - 1; j++) {
            if (data[j] > data[j + 1]) {
                std::swap(data[j], data[j + 1]);
            }
        }
    }
}

template <class T>
void bubbleSortDecreasing(std::vector<T>& data) {
    for (size_t i = 0; i + 1 < data.size(); i++) {
        for (size_t j = 0; j < data.size() - i - 1; j++) {
            if (data[j] < data[j + 1]) {
                std::swap(data[j], data[j + 1]);
            }
        }
    }
}