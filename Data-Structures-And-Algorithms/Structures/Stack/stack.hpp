#pragma once

#include <iostream>


template <class T>
class Stack {
private:
    T* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
    
    void free();
    void copyFrom(const Stack& other);
    void resize(const size_t newCapacity);
    void moveTo(Stack&& other) noexcept;

public:
    Stack();
    Stack(const Stack& other);
    Stack(Stack&& other) noexcept;
    Stack& operator = (const Stack& other);
    Stack& operator = (Stack&& other) noexcept;
    ~Stack();

    void push(const T& element);
    void push(T&& element);
    void pop();

    const T top() const;
    bool isEmpty() const;

    size_t getSize() const;
    size_t getCapacity() const;
    const T* getData() const;
};

template <class T>
void Stack<T>::free() {
    delete[] this->data;
    this->data = nullptr;
    this->size = 0;
    this->capacity = 0;
}

template <class T>
void Stack<T>::copyFrom(const Stack& other) {
    this->size = other.size;
    this->capacity = other.capacity;
    this->data = new T[this->capacity]{};

    for (size_t i = 0; i < this->size; i++) {
        this->data[i] = other.data[i];
    }
}

template <class T>
void Stack<T>::resize(const size_t newCapacity) {
    if (newCapacity <= this->capacity) {
        throw std::runtime_error("New capacity must be "
            "greater than the old one");
    }

    this->capacity = newCapacity;
    T* newData = new T[this->capacity]{};
    for (size_t i = 0; i < this->size; i++) {
        newData[i] = this->data[i];
    }

    delete[] this->data;
    this->data = newData;
}

template <class T>
void Stack<T>::moveTo(Stack&& other) noexcept {
    this->data = other.data;
    this->size = other.size;
    this->capacity = other.capacity;

    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

template <class T>
Stack<T>::Stack() {
    this->size = 0;
    this->capacity = 8;
    this->data = new T[this->capacity]{};
}

template <class T>
Stack<T>::Stack(const Stack& other) {
    this->copyFrom(other);
}

template <class T>
Stack<T>::Stack(Stack&& other) noexcept {
    this->moveTo(std::move(other));
}

template <class T>
Stack<T>& Stack<T>::operator = (const Stack& other) {
    if (this != &other) {
        this->free();
        this->copyFrom(other);
    }

    return *this;
}

template <class T>
Stack<T>& Stack<T>::operator = (Stack&& other) noexcept {
    if (this != &other) {
        this->free();
        this->moveTo(std::move(other));
    }

    return *this;
}

template <class T>
Stack<T>::~Stack() {
    this->free();
}

template <class T>
void Stack<T>::push(const T& element) {
    this->push(T(element));
}

template <class T>
void Stack<T>::push(T&& element) {
    if (this->size == this->capacity) {
        this->resize(this->capacity == 0 ? 8 : this->capacity * 2);
    }

    this->data[this->size] = std::move(element);
    this->size += 1;
}

template <class T>
void Stack<T>::pop() {
    if (!this->size) {
        throw std::runtime_error("The stack is empty");
    }

    this->size -= 1;
}

template <class T>
size_t Stack<T>::getSize() const {
    return this->size;
}

template <class T>
size_t Stack<T>::getCapacity() const {
    return this->capacity;
}

template <class T>
const T* Stack<T>::getData() const {
    return this->data;
}

template <class T>
const T Stack<T>::top() const {
    if (!this->size) {
        throw std::runtime_error("The stack is empty");
    }

    return this->data[this->size - 1];
}

template <class T>
bool Stack<T>::isEmpty() const {
    return this->size == 0;
}