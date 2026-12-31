// https://leetcode.com/problems/move-zeroes/description/
#include <vector>


class Solution {
public:
    void moveZeroes(std::vector<int>& nums) {
        for (size_t i = 0; i < nums.size(); i++) {
            if (!nums[i]) {
                size_t j = i + 1;

                while (j < nums.size() && !nums[j]) {
                    j += 1;
                }

                if (j == nums.size()) {
                    break;
                }

                std::swap(nums[i], nums[j]);
            }
        }
    }
};
