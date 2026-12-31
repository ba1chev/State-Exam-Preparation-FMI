// https://leetcode.com/problems/permutation-difference-between-two-strings/description/?fbclid=IwZXh0bgNhZW0CMTEAAR0b8EZjz1lC0NZ9e1AwSoMI6Jpr6wsUSrJWxfa01O5Bs-TDEUrtOv4o28E_aem_5z9ppXTeEKw5scnwfDIMVg
#include <string>


class Solution {
public:
    int findPermutationDifference(std::string s, std::string t) {
        int counter = 0;

        for (int i = 0; i < s.size(); i++) {
            for (int j = 0; j < t.size(); j++) {
                if (s[i] == t[j]) {
                    if (i - j < 0) {
                        counter += -1 * (i - j);
                    } else {
                        counter += (i - j);
                    }
                }
            }
        }
        
        return counter;
    }
};