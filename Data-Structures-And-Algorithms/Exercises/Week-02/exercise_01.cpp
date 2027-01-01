// https://leetcode.com/problems/contains-duplicate/
#include <vector>
#include <unordered_map>


class Solution {
public:
    bool containsDuplicate(std::vector<int>& nums) {
        std::unordered_map<int, int> counter;
        for (const int& currentNumber: nums) {
            counter[currentNumber] = 0;
        }
        for (const int& currentNumber: nums) {
            counter[currentNumber] += 1;
        }
        
        for (const auto& currentPair: counter) {
            if (currentPair.second > 1) {
                return true;
            }
        }
        
        return false;
    }
};