// https://leetcode.com/problems/jewels-and-stones/?fbclid=IwZXh0bgNhZW0CMTEAAR3SN9AhD4-rjbWUJFrszohCxj-tnBVQYb3ZHs7vAIalUpurrw949b1NIgM_aem_TjgNybsvJMudsZwmdB7VFw
#include <string>


class Solution {
public:
    int numJewelsInStones(std::string jewels, std::string stones) {
        int counter = 0;

        for (size_t i = 0; i < jewels.size(); i++) {
            for (size_t j = 0; j < stones.size(); j++) {
                if (jewels[i] == stones[j]) {
                    counter += 1;
                }
            }
        }
        
        return counter;
    }
};