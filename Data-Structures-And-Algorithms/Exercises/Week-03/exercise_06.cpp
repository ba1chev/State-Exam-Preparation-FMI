// https://leetcode.com/problems/search-in-rotated-sorted-array/
#include <vector>


class Solution {
public:
    int binarySearch(const std::vector<int>& data, const int target,
        const int leftIndex, const int rightIndex) {
        int left = leftIndex;
        int right = rightIndex - 1;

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

    int findPivotIndex(const std::vector<int>& data) {
        int left = 0;
        int right = data.size() - 1;

        while (left < right) {
            int middle = left + (right - left) / 2;
            
            if (data[middle] > data[right]) {
                left = middle + 1;
            } else {
                right = middle;
            }
        }

        return left;
    }

    int search(std::vector<int>& nums, int target) {
        size_t pivotIndex = this->findPivotIndex(nums);

        if (pivotIndex == nums.size()) {
            return this->binarySearch(nums, target, 0, nums.size());
        } else {            
            int leftDataSearchIndex = this->binarySearch(nums, target, 0, pivotIndex);
            int rightDataSearchIndex = this->binarySearch(nums, target, pivotIndex, nums.size());

            if (leftDataSearchIndex != -1) {
                return leftDataSearchIndex;
            } else if (rightDataSearchIndex != -1) {
                return rightDataSearchIndex;
            } else {
                return -1;
            }
        }
    }
};