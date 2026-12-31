#include "selection_sort.cpp"


template <class T>
void serializeData(const std::vector<T>& data, std::ostream& os) {
    for (size_t i = 0; i < data.size(); i++) {
        os << data[i] << " ";  
    }
    os << std::endl;
}

int main() {
    std::vector<int32_t> vector = {1, -5, 3, 15, 0, 101, 1};

    // increasing order
    selectionSortIncreasing<int32_t>(vector);
    serializeData<int32_t>(vector, std::cout);

    // decreasing order
    selectionSortDecreasing<int32_t>(vector);
    serializeData<int32_t>(vector, std::cout);

    return 0;
}