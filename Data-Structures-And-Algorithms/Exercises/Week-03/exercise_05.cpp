// https://leetcode.com/problems/single-element-in-a-sorted-array/
#include <vector>


class Solution {
public:
    int singleNonDuplicate(std::vector<int>& nums) {
        int result = 0;
        for (const int& currentNumber: nums) {
            result ^= currentNumber;
        }
        
        return result;
    }
};