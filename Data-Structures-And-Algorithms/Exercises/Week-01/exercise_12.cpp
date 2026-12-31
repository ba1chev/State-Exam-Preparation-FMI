// https://leetcode.com/problems/find-if-digit-game-can-be-won/?fbclid=IwZXh0bgNhZW0CMTEAAR2frYNiP2UGW6LLqOUUFL9effg55voQ27W4UXtPogbOiKjiKgMR5o48wK4_aem_Xh4wbNaKuqu2mlx5yXh6fA
#include <vector>


class Solution {
public:
    bool isSingleDigit(const int digit) {
        return digit > 0 && digit < 10;
    }

    bool canAliceWin(std::vector<int>& nums) {
        size_t singleDigitsSum = 0;
        size_t allDigitsSum = 0;
        for (size_t i = 0; i < nums.size(); i++) {
            allDigitsSum += nums[i];
            if (this->isSingleDigit(nums[i])) {
                singleDigitsSum += nums[i];
            }
        }
        
        return singleDigitsSum != (allDigitsSum - singleDigitsSum);
    }
};