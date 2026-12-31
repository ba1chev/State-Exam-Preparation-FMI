// https://leetcode.com/problems/single-number-ii/description/
#include <vector>
#include <unordered_map>


class Solution {
public:
    int singleNumber(std::vector<int>& nums) {
        std::unordered_map<int, int> counter;
        for (size_t i = 0; i < nums.size(); i++) {
            counter[nums[i]] = 0;
        }
                
        for (size_t i = 0; i < nums.size(); i++) {
            counter[nums[i]] += 1;
        }
        
        for (const auto& currentElement: counter) {
            if (currentElement.second == 1) {
                return currentElement.first;
            }
        }
        
        return -1;
    }
};