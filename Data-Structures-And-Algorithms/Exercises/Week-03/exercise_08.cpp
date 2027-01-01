// https://leetcode.com/problems/first-bad-version/
// The API isBadVersion is defined for you.
// bool isBadVersion(int version);


class Solution {
public:
    int firstBadVersion(int number) {
        int left = 0;
        int right = number;

        while (left <= right) {
            int middle = left + (right - left) / 2;

            if (!isBadVersion(middle)) {
                left = middle + 1;
            } else {
                right = middle - 1;
            }
        }

        return left;
    }
};