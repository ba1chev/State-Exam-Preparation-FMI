#include <vector>


int linearSearch(const std::vector<int>& data, const int target) {
    for (size_t i = 0; i < data.size(); i++) {
        if (data[i] == target) {
            return i;
        }
    }
    
    return -1;
}