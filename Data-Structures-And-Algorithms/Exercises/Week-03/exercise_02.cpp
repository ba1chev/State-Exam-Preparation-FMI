// https://leetcode.com/problems/sqrtx/
#include <iostream>


class Solution {
public:
    int mySqrt(int number) {
        for (size_t i = 0; i <= number; i++) {
            if (i * i == number) {
                return i;
            }
            else if (i * i > number) {
                return i - 1;
            }
        }
        
        return -1;
    }
};