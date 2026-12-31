// https://leetcode.com/problems/convert-an-array-into-a-2d-array-with-conditions/description/?fbclid=IwZXh0bgNhZW0CMTEAAR0gzMh_YHR0BpMHEfojkn83mKjjKDaBdkAAnz3B4CEb1_9It3Alsq8DBus_aem_-T_-RK2zI0rxH5r-7Do0sA
#include <vector>
#include <algorithm>


class Solution {
public:
    std::vector<std::vector<int>> findMatrix(std::vector<int>& nums) {
        std::vector<int> counter(201, 0);
        for (size_t i = 0; i < nums.size(); i++) {
            counter[nums[i]] += 1;
        }
        size_t countOfLevels = 0;
        for (size_t i = 0; i < 201; i++) {
            if (counter[i] > countOfLevels) {
                countOfLevels = counter[i];
            }
        }
        
        
        std::vector<std::vector<int>> result;
        while (countOfLevels > 0) {
            std::vector<int> currentLevel;

            for (size_t i = 0; i < 201; i++) {
                if (counter[i] == countOfLevels) {
                    currentLevel.push_back(i);
                    counter[i] -= 1;
                }
            }
    
            if (currentLevel.size() != 0) {
                result.push_back(currentLevel);
            }            
            countOfLevels -= 1;
        }
        
        return result;
    }
};