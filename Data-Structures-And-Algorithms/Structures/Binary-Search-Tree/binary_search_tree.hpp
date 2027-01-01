#pragma once

#include <algorithm>
#include <queue>
#include <iostream>
#include <utility>


template <class T>
struct Node {
public:
    Node<T>* leftNode = nullptr;
    Node<T>* rightNode = nullptr;
    T data = T{};

    Node(const T& data);
    
    Node(Node<T>* leftNode, 
        Node<T>* rightNode, const T& data);
};

template <class T>
Node<T>::Node(Node<T>* leftNode,
    Node<T>* rightNode, const T& data) {
    this->leftNode = leftNode;
    this->rightNode = rightNode;
    this->data = data;
}

template <class T>
Node<T>::Node(const T& data) {
    this->data = data;
    this->leftNode = nullptr;
    this->rightNode = nullptr;
}


template <class T>
class BinarySearchTree {
private:
    Node<T>* root = nullptr;

    void free();
    void copyFrom(const BinarySearchTree& other);
    void moveTo(BinarySearchTree&& other) noexcept;

    void recursiveInsert(Node<T>*& currentNode, const T& data);
    bool recursiveRemove(Node<T>*& currentNode, const T& data);
    bool recursiveContains(Node<T>* currentNode, const T& data) const;
    void recursiveGetSize(Node<T>* currentNode, int& counter) const;
    int recursiveGetHeight(Node<T>* currentNode) const;
    void recursiveGetCountLeaves(Node<T>* currentNode, int& counter) const;

public:
    BinarySearchTree(const T& data);
    BinarySearchTree(const BinarySearchTree& other);
    BinarySearchTree(BinarySearchTree&& other) noexcept;
    BinarySearchTree& operator = (const BinarySearchTree& other);
    BinarySearchTree& operator = (BinarySearchTree&& other) noexcept;
    ~BinarySearchTree();

    void insert(const T& data);
    bool remove(const T& data);
    bool contains(const T& data) const;
    void clear();

    bool isEmpty() const;
    size_t getSize() const;
    size_t getHeight() const;
    size_t getCountLeaves() const;

    template <class V>
    friend std::ostream& operator << (std::ostream& os, const BinarySearchTree<V>& tree);
};


template <class T>
void BinarySearchTree<T>::free() {
    std::queue<Node<T>*> q;
    q.push(this->root);

    while (!q.empty()) {
        size_t qSize = q.size();

        for (size_t i = 0; i < qSize; i++) {
            Node<T>* currentNode = q.front();
            q.pop();

            if (currentNode != nullptr) {
                if (currentNode->leftNode != nullptr) {
                    q.push(currentNode->leftNode);
                }
                if (currentNode->rightNode != nullptr) {
                    q.push(currentNode->rightNode);
                }
            }

            delete currentNode;
            currentNode = nullptr;
        }
    }

    this->root = nullptr;
}

template <class T>
void BinarySearchTree<T>::copyFrom(const BinarySearchTree& other) {
    std::queue<Node<T>*> queue;
    std::queue<Node<T>*> otherQueue;
    
    if (other.root == nullptr) {
        return;
    }

    this->root = new Node<T>(other.root->data);
    queue.push(this->root);
    otherQueue.push(other.root);
    
    while (!otherQueue.empty()) {
        size_t otherQueueSize = otherQueue.size();

        for (size_t i = 0; i < otherQueueSize; i++) {
            Node<T>* currentNode = queue.front();
            Node<T>* otherCurrentNode = otherQueue.front();

            queue.pop();
            otherQueue.pop();

            if (otherCurrentNode->leftNode != nullptr) {
                currentNode->leftNode = new Node<T>(
                    otherCurrentNode->leftNode->data);
                queue.push(currentNode->leftNode);
                otherQueue.push(otherCurrentNode->leftNode);
            }
            if (otherCurrentNode->rightNode != nullptr) {
                currentNode->rightNode = new Node<T>(
                    otherCurrentNode->rightNode->data);
                queue.push(currentNode->rightNode);
                otherQueue.push(otherCurrentNode->rightNode);
            }
        }
    }
}

template <class T>
void BinarySearchTree<T>::moveTo(BinarySearchTree&& other) noexcept {
    this->root = other.root;
    other.root = nullptr;
}

template <class T>
void BinarySearchTree<T>::recursiveInsert(Node<T>*& currentNode, const T& data) {
    if (currentNode == nullptr) {
        currentNode = new Node<T>(data);
        currentNode->leftNode = nullptr;
        currentNode->rightNode = nullptr;
        return;
    }

    if (currentNode->data > data) {
        this->recursiveInsert(currentNode->leftNode, data);
    } else if (currentNode->data < data) {
        this->recursiveInsert(currentNode->rightNode, data);
    }
}

template <class T>
bool BinarySearchTree<T>::recursiveRemove(Node<T>*& currentNode, const T& data) {
    if (currentNode == nullptr) {
        return false;
    }

    if (currentNode->data > data) {
        return this->recursiveRemove(currentNode->leftNode, data);
    } else if (currentNode->data < data) {
        return this->recursiveRemove(currentNode->rightNode, data);
    }

    if (currentNode->leftNode != nullptr && currentNode->rightNode != nullptr) {
        Node<T>* minNode = currentNode->rightNode;
        while (minNode->leftNode != nullptr) {
            minNode = minNode->leftNode;
        }

        currentNode->data = minNode->data;
        return this->recursiveRemove(currentNode->rightNode, currentNode->data);
    }

    Node<T>* nodeToDelete = currentNode;
    currentNode = currentNode->leftNode != nullptr ? 
        currentNode->leftNode : currentNode->rightNode;
    delete nodeToDelete;
    return true;
}

template <class T>
bool BinarySearchTree<T>::recursiveContains(Node<T>* currentNode, const T& data) const {
    if (currentNode == nullptr) {
        return false;
    }

    if (currentNode->data > data) {
        return this->recursiveContains(currentNode->leftNode, data);
    } else if (currentNode->data < data) {
        return this->recursiveContains(currentNode->rightNode, data);
    } else {
        return true;
    }
}

template <class T>
void BinarySearchTree<T>::recursiveGetSize(Node<T>* currentNode, int& counter) const {
    if (currentNode == nullptr) {
        return;
    }

    counter += 1;
    this->recursiveGetSize(currentNode->leftNode, counter);
    this->recursiveGetSize(currentNode->rightNode, counter);
}

template <class T>
int BinarySearchTree<T>::recursiveGetHeight(Node<T>* currentNode) const {
    if (currentNode == nullptr) {
        return 0;
    } else {
        return 1 + std::max(
            this->recursiveGetHeight(currentNode->leftNode), 
            this->recursiveGetHeight(currentNode->rightNode));
    }
}

template <class T>
void BinarySearchTree<T>::recursiveGetCountLeaves(Node<T>* currentNode, int& counter) const {
    if (currentNode == nullptr) {
        return;
    }
    if (currentNode->leftNode == nullptr && 
        currentNode->rightNode == nullptr) {
        counter += 1;
        return;
    }

    this->recursiveGetCountLeaves(currentNode->leftNode, counter);
    this->recursiveGetCountLeaves(currentNode->rightNode, counter);
}

template <class T>
BinarySearchTree<T>::BinarySearchTree(const T& data) {
    this->root = new Node<T>(data);
    this->root->leftNode = nullptr;
    this->root->rightNode = nullptr;
}

template <class T>
BinarySearchTree<T>::BinarySearchTree(const BinarySearchTree& other) {
    this->copyFrom(other);
}

template <class T>
BinarySearchTree<T>::BinarySearchTree(BinarySearchTree&& other) noexcept {
    this->moveTo(std::move(other));
}

template <class T>
BinarySearchTree<T>& BinarySearchTree<T>::operator = (const BinarySearchTree& other) {
    if (this != &other) {
        this->free();
        this->copyFrom(other);
    }

    return *this;
}

template <class T>
BinarySearchTree<T>& BinarySearchTree<T>::operator = (BinarySearchTree&& other) noexcept {
    if (this != &other) {
        this->free();
        this->moveTo(std::move(other));
    }

    return *this;
}

template <class T>
BinarySearchTree<T>::~BinarySearchTree() {
    this->free();
}

template <class T>
void BinarySearchTree<T>::insert(const T& data) {
    this->recursiveInsert(this->root, data);
}

template <class T>
bool BinarySearchTree<T>::remove(const T& data) {
    return this->recursiveRemove(this->root, data);
}

template <class T>
bool BinarySearchTree<T>::contains(const T& data) const {
    return this->recursiveContains(this->root, data);
}

template <class T>
void BinarySearchTree<T>::clear() {
    this->free();
}

template <class T>
bool BinarySearchTree<T>::isEmpty() const {
    return this->root == nullptr;
}

template <class T>
size_t BinarySearchTree<T>::getSize() const {
    int counter = 0;
    this->recursiveGetSize(this->root, counter);
    return counter;
}

template <class T>
size_t BinarySearchTree<T>::getHeight() const {
    return this->recursiveGetHeight(this->root);
}

template <class T>
size_t BinarySearchTree<T>::getCountLeaves() const {
    int counter = 0;
    this->recursiveGetCountLeaves(this->root, counter);
    return counter;
}

template <class T>
std::ostream& operator << (std::ostream& os, const BinarySearchTree<T>& tree) {
    if (tree.root == nullptr) {
        return os;
    }

    std::queue<Node<T>*> q;
    size_t levelCounter = 0;
    q.push(tree.root);

    while (!q.empty()) {
        size_t qSize = q.size();
        os << "[LEVEL " << levelCounter << "] ";

        for (size_t i = 0; i < qSize; i++) {
            Node<T>* currentNode = q.front();
            q.pop();

            os << currentNode->data << " ";
            if (currentNode->leftNode != nullptr) {
                q.push(currentNode->leftNode);
            }
            if (currentNode->rightNode != nullptr) {
                q.push(currentNode->rightNode);
            }
        }

        os << std::endl;
        levelCounter += 1;
    }

    return os;
}