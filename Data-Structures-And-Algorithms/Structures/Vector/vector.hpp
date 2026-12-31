#pragma once

#include <iostream>
#include <stdexcept>
#include <utility>

namespace VECTOR_UTILS {
    size_t getClosestPowerOf2(const size_t number);
};

template <class T>
class Vector {
private:
    T* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;

    void free();
    void copyFrom(const Vector& other);
    void moveTo(Vector&& other) noexcept;
    void resize(const size_t newCapacity);

public:
    Vector();
    explicit Vector(const size_t capacity);
    Vector(const Vector& other);
    Vector(Vector&& other) noexcept;
    Vector& operator = (const Vector& other);
    Vector& operator = (Vector&& other) noexcept;
    ~Vector();

    const T& operator [] (const size_t index) const;
    T& operator [] (const size_t index);

    size_t getSize() const;
    size_t getCapacity() const;
    const T* getData() const;

    void pushBack(const T& element);
    void pushBack(T&& element);
    void popBack();

    template <class V>
    friend std::ostream& operator << (std::ostream& os, const Vector<V>& vector);

    template <class V>
    friend std::istream& operator >> (std::istream& is, Vector<V>& vector);
};

inline size_t VECTOR_UTILS::getClosestPowerOf2(const size_t number) {
    size_t result = 1;
    while (result < number && result > 0) {
        result <<= 1;
    }

    return result;
}

template <class T>
void Vector<T>::free() {
    delete[] this->data;
    this->data = nullptr;
    this->size = 0;
    this->capacity = 0;
}

template <class T>
void Vector<T>::copyFrom(const Vector& other) {
    this->capacity = other.capacity;
    this->size = other.size;
    this->data = new T[this->capacity]{};
    for (size_t i = 0; i < this->size; i++) {
        this->data[i] = other.data[i];
    }
}

template <class T>
void Vector<T>::moveTo(Vector&& other) noexcept {
    this->data = other.data;
    this->size = other.size;
    this->capacity = other.capacity;

    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

template <class T>
void Vector<T>::resize(const size_t newCapacity) {
    if (newCapacity <= this->capacity) {
        throw std::runtime_error("New capacity must be greater");
    }

    this->capacity = newCapacity;
    T* newData = new T[this->capacity]{};
    for (size_t i = 0; i < this->size; i++) {
        newData[i] = std::move(this->data[i]);
    }

    delete[] this->data;
    this->data = newData;
}

template <class T>
Vector<T>::Vector() {
    this->size = 0;
    this->capacity = 8;
    this->data = new T[this->capacity]{};
}

template <class T>
Vector<T>::Vector(const size_t capacity) {
    this->size = 0;
    this->capacity = VECTOR_UTILS::getClosestPowerOf2(capacity);
    this->data = new T[this->capacity]{};
}

template <class T>
Vector<T>::Vector(const Vector& other) {
    this->copyFrom(other);
}

template <class T>
Vector<T>::Vector(Vector&& other) noexcept {
    this->moveTo(std::move(other));
}

template <class T>
Vector<T>& Vector<T>::operator = (const Vector& other) {
    if (this != &other) {
        this->free();
        this->copyFrom(other);
    }

    return *this;
}

template <class T>
Vector<T>& Vector<T>::operator = (Vector&& other) noexcept {
    if (this != &other) {
        this->free();
        this->moveTo(std::move(other));
    }

    return *this;
}

template <class T>
Vector<T>::~Vector() {
    this->free();
}

template <class T>
const T& Vector<T>::operator [] (const size_t index) const {
    if (index >= this->size) {
        throw std::out_of_range("Index is out of range");
    }
    return this->data[index];
}

template <class T>
T& Vector<T>::operator [] (const size_t index) {
    if (index >= this->size) {
        throw std::out_of_range("Index is out of range");
    }
    return this->data[index];
}

template <class T>
size_t Vector<T>::getSize() const {
    return this->size;
}

template <class T>
size_t Vector<T>::getCapacity() const {
    return this->capacity;
}

template <class T>
const T* Vector<T>::getData() const {
    return this->data;
}

template <class T>
void Vector<T>::pushBack(const T& element) {
    this->pushBack(T(element));
}

template <class T>
void Vector<T>::pushBack(T&& element) {
    if (this->size == this->capacity) {
        this->resize(VECTOR_UTILS::getClosestPowerOf2(this->size + 1));
    }

    this->data[this->size] = std::move(element);
    this->size += 1; 
}

template <class T>
void Vector<T>::popBack() {
    if (!this->size) {
        throw std::runtime_error("The vector is empty");
    }

    this->size -= 1;
}

template <class T>
std::ostream& operator << (std::ostream& os, const Vector<T>& vector) {
    os << "[ ";
    for (size_t i = 0; i < vector.size; i++) {
        os << vector.data[i] << " ";
    }
    os << "]";

    return os;
}

template <class T>
std::istream& operator >> (std::istream& is, Vector<T>& vector) {
    vector.free();
    is >> vector.size;
    vector.capacity = VECTOR_UTILS::getClosestPowerOf2(vector.size);
    vector.data = new T[vector.capacity]{};

    for (size_t i = 0; i < vector.size; i++) {
        is >> vector.data[i];       
    }
    
    return is;
}