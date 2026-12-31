// https://leetcode.com/problems/rotate-array/description/
#include <stack>
#include <vector>


class Solution {
public:
    void rotate(std::vector<int>& nums, int k) {
        std::stack<int> st;
        size_t arraySize = nums.size();
        k %= arraySize;

        for (size_t i = arraySize - k; i < arraySize; i++) {
            st.push(nums[i]);
        }
        for (size_t i = 0; i < arraySize - k; i++) {
            st.push(nums[i]);
        }
        
        nums.clear();
        while (!st.empty()) {
            nums.push_back(st.top());
            st.pop();
        }

        std::reverse(nums.begin(), nums.end());
    }
};