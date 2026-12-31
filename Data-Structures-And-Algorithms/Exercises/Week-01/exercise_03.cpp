// https://leetcode.com/problems/single-number/
#include <vector>


class Solution {
public:
    int singleNumber(std::vector<int>& nums) {
        int result = 0;
        for (size_t i = 0; i < nums.size(); i++) {
            result ^= nums[i];
        }
        
        return result;
    }
};