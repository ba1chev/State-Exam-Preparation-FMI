// https://leetcode.com/problems/search-a-2d-matrix/
#include <vector>


class Solution {
public:
    bool searchMatrix(std::vector<std::vector<int>>& matrix, int target) {
       int left = 0;
       int right = matrix.size() * matrix[0].size() - 1;

        while (left <= right) {
            int middle = left + (right - left) / 2;
            int rowIndex = middle / matrix[0].size();
            int colIndex = middle % matrix[0].size();

            if (matrix[rowIndex][colIndex] > target) {
                right = middle - 1;
            } else if (matrix[rowIndex][colIndex] < target) {
                left = middle + 1;
            } else {
                return true;
            }
        }

        return false;
    }
};