// https://leetcode.com/problems/first-missing-positive/
#include <vector>


class Solution {
public:
    int firstMissingPositive(std::vector<int>& nums) {
        const int maxNumber = nums.size();
        std::vector<bool> counter(maxNumber + 1, false);
        for (const int& currentNumber: nums) {
            if (currentNumber > 0 && currentNumber <= maxNumber) {
                counter[currentNumber] = true;
            }
        }
        
        for (size_t i = 1; i < counter.size(); i++) {
            if (!counter[i]) {
                return i;
            }
        }
        
        return maxNumber + 1;
    }
};