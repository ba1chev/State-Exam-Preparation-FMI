// https://leetcode.com/problems/group-the-people-given-the-group-size-they-belong-to/?fbclid=IwZXh0bgNhZW0CMTEAAR1vHQvmKGVbMH5VKjKnr54_Nhv-fZV8CIAe3aew2-rj5ykLMztxo3dSDCE_aem_ecuxYRWZ8cYwLwt821Vgnw
#include <vector>


class Solution {
public:
    std::vector<std::vector<int>> groupThePeople(std::vector<int>& groupSizes) {
        size_t maxNumber = groupSizes.size();
        std::vector<std::vector<int>> result;
        for (size_t i = 1; i <= maxNumber; i++) {
            std::vector<std::vector<int>> vendingMachineContainer(maxNumber / i);
            size_t currentVendingMachineIndex = 0;

            for (size_t j = 0; j < groupSizes.size(); j++) {
                if (groupSizes[j] == i && 
                    vendingMachineContainer[currentVendingMachineIndex].size() != i) {
                    vendingMachineContainer[currentVendingMachineIndex].push_back(j);
                } else if (groupSizes[j] == i &&
                    vendingMachineContainer[currentVendingMachineIndex].size() == i) {
                    currentVendingMachineIndex += 1;
                    vendingMachineContainer[currentVendingMachineIndex].push_back(j);
                }
            }
            
            for (const std::vector<int>& currentVendingMachine: 
                    vendingMachineContainer) {
                if (currentVendingMachine.size() != 0) {
                    result.push_back(currentVendingMachine);
                }
            }
        }

        return result;
    }
};