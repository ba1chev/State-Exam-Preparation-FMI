// https://leetcode.com/problems/peak-index-in-a-mountain-array/
#include <vector>


class Solution {
public:
    int findPivotIndex(const std::vector<int>& data) {
        int left = 0;
        int right = data.size() - 1;

        while (left <= right) {
            int middle = left + (right - left) / 2;

            if (data[middle] < data[middle + 1]) {
                left = middle + 1;
            } else {
                right = middle - 1;
            }
        }

        return left;
    }

    int peakIndexInMountainArray(std::vector<int>& data) {
        return this->findPivotIndex(data);
    }
};