#include <vector>
#include <iostream>


template <class T>
void selectionSortIncreasing(std::vector<T>& data) {
    for (size_t i = 0; i < data.size(); i++) {
        T minElement = data[i];
        size_t minIndex = i;

        for (size_t j = i + 1; j < data.size(); j++) {
            if (data[j] < minElement) {
                minElement = data[j];
                minIndex = j;
            }
        }
        
        if (data[i] > minElement) {
            std::swap(data[i], data[minIndex]);
        }
    }
}


template <class T>
void selectionSortDecreasing(std::vector<T>& data) {
    for (size_t i = 0; i < data.size(); i++) {
        T maxElement = data[i];
        size_t maxIndex = i;
        
        for (size_t j = i + 1; j < data.size(); j++) {
            if (data[j] > maxElement) {
                maxElement = data[j];
                maxIndex = j;
            }
        }
        
        if (data[i] < maxElement) {
            std::swap(data[i], data[maxIndex]);
        }
    }
}