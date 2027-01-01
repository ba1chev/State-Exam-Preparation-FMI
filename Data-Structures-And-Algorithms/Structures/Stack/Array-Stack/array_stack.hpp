#pragma once

#include <iostream>


template <class T>
class ArrayStack {
private:
    T* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;
    
    void free();
    void copyFrom(const ArrayStack& other);
    void resize(const size_t newCapacity);
    void moveTo(ArrayStack&& other) noexcept;

public:
    ArrayStack();
    ArrayStack(const ArrayStack& other);
    ArrayStack(ArrayStack&& other) noexcept;
    ArrayStack& operator = (const ArrayStack& other);
    ArrayStack& operator = (ArrayStack&& other) noexcept;
    ~ArrayStack();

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
void ArrayStack<T>::free() {
    delete[] this->data;
    this->data = nullptr;
    this->size = 0;
    this->capacity = 0;
}

template <class T>
void ArrayStack<T>::copyFrom(const ArrayStack& other) {
    this->size = other.size;
    this->capacity = other.capacity;
    this->data = new T[this->capacity]{};

    for (size_t i = 0; i < this->size; i++) {
        this->data[i] = other.data[i];
    }
}

template <class T>
void ArrayStack<T>::resize(const size_t newCapacity) {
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
void ArrayStack<T>::moveTo(ArrayStack&& other) noexcept {
    this->data = other.data;
    this->size = other.size;
    this->capacity = other.capacity;

    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

template <class T>
ArrayStack<T>::ArrayStack() {
    this->size = 0;
    this->capacity = 8;
    this->data = new T[this->capacity]{};
}

template <class T>
ArrayStack<T>::ArrayStack(const ArrayStack& other) {
    this->copyFrom(other);
}

template <class T>
ArrayStack<T>::ArrayStack(ArrayStack&& other) noexcept {
    this->moveTo(std::move(other));
}

template <class T>
ArrayStack<T>& ArrayStack<T>::operator = (const ArrayStack& other) {
    if (this != &other) {
        this->free();
        this->copyFrom(other);
    }

    return *this;
}

template <class T>
ArrayStack<T>& ArrayStack<T>::operator = (ArrayStack&& other) noexcept {
    if (this != &other) {
        this->free();
        this->moveTo(std::move(other));
    }

    return *this;
}

template <class T>
ArrayStack<T>::~ArrayStack() {
    this->free();
}

template <class T>
void ArrayStack<T>::push(const T& element) {
    this->push(T(element));
}

template <class T>
void ArrayStack<T>::push(T&& element) {
    if (this->size == this->capacity) {
        this->resize(this->capacity == 0 ? 8 : this->capacity * 2);
    }

    this->data[this->size] = std::move(element);
    this->size += 1;
}

template <class T>
void ArrayStack<T>::pop() {
    if (!this->size) {
        throw std::runtime_error("The stack is empty");
    }

    this->size -= 1;
}

template <class T>
size_t ArrayStack<T>::getSize() const {
    return this->size;
}

template <class T>
size_t ArrayStack<T>::getCapacity() const {
    return this->capacity;
}

template <class T>
const T* ArrayStack<T>::getData() const {
    return this->data;
}

template <class T>
const T ArrayStack<T>::top() const {
    if (!this->size) {
        throw std::runtime_error("The stack is empty");
    }

    return this->data[this->size - 1];
}

template <class T>
bool ArrayStack<T>::isEmpty() const {
    return this->size == 0;
}