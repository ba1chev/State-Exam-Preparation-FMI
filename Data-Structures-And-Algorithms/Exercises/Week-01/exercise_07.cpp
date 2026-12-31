// https://leetcode.com/problems/rotate-image/
#include <vector>


class Solution {
public:
    void transpose(std::vector<std::vector<int>>& matrix,
        const int countOfRows, const int countOfCols) {
        for (size_t i = 0; i < countOfRows; i++) {
            for (size_t j = i + 1; j < countOfCols; j++) {
                std::swap(matrix[i][j], matrix[j][i]);
            }
        }
    }

    void reverseMatrixRows(std::vector<std::vector<int>>& matrix,
        const int countOfRows) {
        for (size_t i = 0; i < countOfRows; i++) {
            std::reverse(matrix[i].begin(), matrix[i].end());
        }
    }

    void rotate(std::vector<std::vector<int>>& matrix) {
        this->transpose(matrix, matrix.size(), matrix[0].size());
        this->reverseMatrixRows(matrix, matrix.size());
    }
};