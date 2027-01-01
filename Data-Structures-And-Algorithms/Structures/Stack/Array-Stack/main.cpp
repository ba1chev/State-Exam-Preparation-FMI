#include "array_stack.hpp"

#include <string>


template <class T>
void printStackInfo(const std::string& label, const ArrayStack<T>& stack) {
    std::cout << label << " -> size: " << stack.getSize()
        << ", capacity: " << stack.getCapacity()
        << ", is empty: " << stack.isEmpty();
    if (!stack.isEmpty()) {
        std::cout << ", top: " << stack.top();
    }
    std::cout << std::endl;
}

template <class T>
void printAndEmptyStack(const std::string& label, ArrayStack<T>& stack) {
    std::cout << label << " -> ";
    while (!stack.isEmpty()) {
        std::cout << stack.top() << " ";
        stack.pop();
    }
    std::cout << std::endl;
}

int main() {
    std::cout << std::boolalpha;

    ArrayStack<int> stack;
    printStackInfo("new stack", stack);

    for (int i = 0; i < 10; i++) {
        stack.push(i);
    }
    printStackInfo("after 10 pushes", stack);

    stack.pop();
    printStackInfo("after pop", stack);

    ArrayStack<int> copiedStack(stack);
    copiedStack.push(100);
    printStackInfo("copied stack after push", copiedStack);
    printStackInfo("original stack", stack);

    ArrayStack<int> movedStack(std::move(copiedStack));
    printStackInfo("moved stack", movedStack);
    printStackInfo("source after move", copiedStack);

    copiedStack.push(7);
    printStackInfo("source after new push", copiedStack);

    printAndEmptyStack("elements of moved stack", movedStack);
    printStackInfo("moved stack after emptying", movedStack);

    try {
        movedStack.pop();
    } catch (const std::runtime_error& error) {
        std::cout << "pop from empty stack -> " << error.what() << std::endl;
    }

    ArrayStack<std::string> words;
    words.push("first");
    words.push("second");
    words.push("third");
    printAndEmptyStack("words in reverse order", words);

    return 0;
}
