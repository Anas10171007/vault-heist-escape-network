#pragma once

template <typename T>
class DynArray {
public:
    DynArray() : data(nullptr), count(0), capacity(0) {
    }

    DynArray(const DynArray& other) : data(nullptr), count(0), capacity(0) {
        copyFrom(other);
    }

    DynArray& operator=(const DynArray& other) {
        if (this == &other) {
            return *this;
        }
        clearStorage();
        copyFrom(other);
        return *this;
    }

    ~DynArray() {
        clearStorage();
    }

    void push(const T& value) {
        if (count == capacity) {
            grow();
        }
        data[count] = value;
        ++count;
    }

    T pop() {
        if (empty()) {
            return T();
        }
        --count;
        T removed = data[count];
        data[count] = T();
        return removed;
    }

    T& at(int index) {
        return data[index];
    }

    const T& at(int index) const {
        return data[index];
    }

    T& operator[](int index) {
        return at(index);
    }

    const T& operator[](int index) const {
        return at(index);
    }

    int size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }

    void clear() {
        while (count > 0) {
            --count;
            data[count] = T();
        }
    }

private:
    T* data;
    int count;
    int capacity;

    void grow() {
        const int newCapacity = capacity == 0 ? 4 : capacity * 2;
        T* next = new T[newCapacity];
        for (int i = 0; i < count; ++i) {
            next[i] = data[i];
        }
        delete[] data;
        data = next;
        capacity = newCapacity;
    }

    void clearStorage() {
        delete[] data;
        data = nullptr;
        count = 0;
        capacity = 0;
    }

    void copyFrom(const DynArray& other) {
        count = other.count;
        capacity = other.capacity;
        data = capacity == 0 ? nullptr : new T[capacity];
        for (int i = 0; i < count; ++i) {
            data[i] = other.data[i];
        }
    }
};
