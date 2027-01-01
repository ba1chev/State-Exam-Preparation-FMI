#include <vector>


int binarySearch(const std::vector<int>& data, const int target) {
    int left = 0;
    int right = data.size() - 1;

    while (left <= right) {
        int middle = left + (right - left) / 2;

        if (data[middle] > target) {
            right = middle - 1;
        } else if (data[middle] < target) {
            left = middle + 1;
        } else {
            return middle;
        }
    }

    return -1;
}