// https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/?envType=problem-list-v2&envId=binary-search
#include <vector>


class Solution {
public:
    int findPivotIndex(const std::vector<int>& data) {
        int left = 0;
        int right = data.size() - 1;

        while (left < right) {
            int middle = left + (right - left) / 2;

            if (data[middle] > data[right]) {
                left = middle + 1;
            } else if (data[middle] < data[right]) {
                right = middle;
            } else {
                right -= 1;
            }
        }

        return left;
    }

    int findMin(std::vector<int>& nums) {
        int pivotIndex = this->findPivotIndex(nums);
        if (pivotIndex != -1) {
            return std::min(nums[0], nums[pivotIndex]);
        } else {
            return nums[0];
        }
    }
};