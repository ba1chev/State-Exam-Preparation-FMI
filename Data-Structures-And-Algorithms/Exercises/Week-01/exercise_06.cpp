// https://leetcode.com/problems/plus-one/description/
#include <vector>


class Solution {
public:
    std::vector<int> plusOne(std::vector<int>& digits) {
        size_t currentIndex = digits.size() - 1;
        std::vector<int> result = digits;

        while (currentIndex > 0 && result[currentIndex] == 9) {
            result[currentIndex] = 0;
            currentIndex -= 1;
        }
        
        result[currentIndex] += 1;
        if (result[0] == 10) {
            result[0] = 1;
            for (size_t i = 1; i < result.size(); i++) {
                result[i] = 0;
            }
            result.push_back(0);
        }

        return result;
    }
};