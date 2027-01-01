// https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
#include <vector>


class Solution {
public:
    int upperBound(const std::vector<int>& data, const int target) {
        int left = 0;
        int right = data.size() - 1;

        while (left <= right) {
            int middle = left + (right - left) / 2;

            if (data[middle] > target) {
                right = middle - 1;
            } else {
                left = middle + 1;
            }
        }
        
        return left;
    }

    int lowerBound(const std::vector<int>& data, const int target) {
        int left = 0;
        int right = data.size() - 1;

        while (left <= right) {
            int middle = left + (right - left) / 2;

            if (data[middle] >= target) {
                right = middle - 1;
            } else {
                left = middle + 1;
            }
        }
        
        return left;
    }

    std::vector<int> searchRange(std::vector<int>& nums, int target) {
        int firstIndex = this->lowerBound(nums, target);
        if (firstIndex == nums.size() || nums[firstIndex] != target) {
            return {-1, -1};
        }

        int secondIndex = this->upperBound(nums, target);
        return {firstIndex, secondIndex - 1};
    }
};