#include "binary_search_tree.hpp"


template <class T>
void printTreeInfo(const BinarySearchTree<T>& tree) {
    std::cout << tree;
    std::cout << "size: " << tree.getSize() 
        << ", height: " << tree.getHeight()
        << ", leaves: " << tree.getCountLeaves()
        << ", is empty: " << tree.isEmpty() << std::endl << std::endl;
}

int main() {
    std::cout << std::boolalpha;

    // insert, the repeated 6 is ignored
    BinarySearchTree<int> tree(8);
    for (const int number: {3, 10, 1, 6, 14, 4, 7, 13, 6}) {
        tree.insert(number);
    }
    std::cout << "after insert:" << std::endl;
    printTreeInfo(tree);

    // contains
    std::cout << "contains 7: " << tree.contains(7) << std::endl;
    std::cout << "contains 5: " << tree.contains(5) << std::endl << std::endl;

    // copy, the changes below do not affect it
    BinarySearchTree<int> copiedTree(tree);

    // remove
    std::cout << "remove 1 (no children): " << tree.remove(1) << std::endl;
    printTreeInfo(tree);

    std::cout << "remove 14 (one child): " << tree.remove(14) << std::endl;
    printTreeInfo(tree);

    std::cout << "remove 8 (root with two children): " << tree.remove(8) << std::endl;
    printTreeInfo(tree);

    std::cout << "remove 99 (missing): " << tree.remove(99) << std::endl << std::endl;

    std::cout << "copied tree:" << std::endl;
    printTreeInfo(copiedTree);

    // move, the source is left empty
    BinarySearchTree<int> movedTree(std::move(copiedTree));
    std::cout << "moved tree size: " << movedTree.getSize() << std::endl;
    std::cout << "source is empty: " << copiedTree.isEmpty() << std::endl << std::endl;

    // clear
    tree.clear();
    std::cout << "after clear:" << std::endl;
    printTreeInfo(tree);

    // insert in empty tree
    tree.insert(5);
    std::cout << "after insert in empty tree:" << std::endl;
    printTreeInfo(tree);

    return 0;
}
