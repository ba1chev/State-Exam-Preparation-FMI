// https://leetcode.com/problems/number-of-islands/description/
#include <vector>


class Solution {
public:
    void backtracking(std::vector<std::vector<char>>& grid,
        const int i, const int j, const int countOfRows, const int countOfCols) {
        if (i < 0 || j < 0 || i >= countOfRows || j >= countOfCols || grid[i][j] == '0') {
            return;
        }

        grid[i][j] = '0';
        this->backtracking(grid, i + 1, j, countOfRows, countOfCols);
        this->backtracking(grid, i, j + 1, countOfRows, countOfCols);
        this->backtracking(grid, i - 1, j, countOfRows, countOfCols);
        this->backtracking(grid, i, j - 1, countOfRows, countOfCols);
    }

    int numIslands(std::vector<std::vector<char>>& grid) {
        int countOfRows = grid.size();
        int countOfCols = grid[0].size();
        int counter = 0;

        for (size_t i = 0; i < countOfRows; i++) {
            for (size_t j = 0; j < countOfCols; j++) {
                if (grid[i][j] == '1') {
                    this->backtracking(grid, i, j, countOfRows, countOfCols);
                    counter += 1;
                }
            }
        }

        return counter;
    }
};