#include <iostream>
#include <cstdint>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include "vector.hpp"

int main() {
    std::cout << "===== pushBack / popBack =====" << std::endl;
    Vector<uint32_t> v1;
    v1.pushBack(47);
    v1.pushBack(13);
    std::cout << v1 << std::endl;
    v1.popBack();
    std::cout << v1 << std::endl;

    std::cout << "===== capacity constructor =====" << std::endl;
    Vector<uint32_t> v2(16);
    std::cout << v2.getCapacity() << " " << 
        v2.getSize() << std::endl;
    for (uint32_t i = 0; i < 10; i++) {
        v2.pushBack(i);
    }
    std::cout << v2 << std::endl;

    std::cout << "===== resize =====" << std::endl;
    Vector<uint32_t> v3;
    for (uint32_t i = 0; i < 20; i++) {
        v3.pushBack(i);
    }
    std::cout << v3 << std::endl;
    std::cout << v3.getCapacity() << " " << 
        v3.getSize() << std::endl;

    std::cout << "===== copy =====" << std::endl;
    Vector<uint32_t> copied(v2);
    copied[0] = 100;
    std::cout << "original: " << v2 << std::endl;
    std::cout << "copy:     " << copied << std::endl;
    copied = v1;
    std::cout << "copy = v1: " << copied << std::endl;

    std::cout << "===== move =====" << std::endl;
    Vector<uint32_t> moved(std::move(v2));
    std::cout << "moved: " << moved << std::endl;
    std::cout << "source size: " << v2.getSize() << std::endl;
    v2 = std::move(moved);
    std::cout << "moved back: " << v2 << std::endl;
    moved.pushBack(1);
    moved.pushBack(2);
    std::cout << "reused after move: " << moved << std::endl;

    std::cout << "===== operator [] =====" << std::endl;
    v2[0] = 42;
    const Vector<uint32_t>& constRef = v2;
    std::cout << constRef[0] << std::endl;

    std::cout << "===== exceptions =====" << std::endl;
    try {
        v2[100] = 1;
    }
    catch (const std::out_of_range& e) {
        std::cout << e.what() << std::endl;
    }
    try {
        Vector<uint32_t> empty;
        empty.popBack();
    }
    catch (const std::runtime_error& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << "===== std::string elements =====" << std::endl;
    Vector<std::string> words;
    for (size_t i = 0; i < 10; i++) {
        words.pushBack("a fairly long word number " + std::to_string(i));
    }
    Vector<std::string> wordsCopy(words);
    wordsCopy[0] = "changed";
    std::cout << words[0] << std::endl;
    std::cout << wordsCopy[0] << std::endl;

    std::cout << "===== pushBack of own element =====" << std::endl;
    Vector<std::string> full(2);
    full.pushBack("the first element of the vector");
    full.pushBack("the second element of the vector");
    full.pushBack(full[0]);
    std::cout << full[2] << std::endl;

    std::cout << "===== operator >> =====" << std::endl;
    std::istringstream input("3 10 20 30");
    Vector<int> fromStream;
    input >> fromStream;
    std::cout << fromStream << std::endl;

    return 0;
}
