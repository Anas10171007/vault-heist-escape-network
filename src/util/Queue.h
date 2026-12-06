#pragma once
#include "util/DynArray.h"

template <typename T>
class Queue {
public:
    Queue() : head(0), count(0) {
        reserve(4);
    }

    void enqueue(const T& value) {
        if (count == cap()) {
            grow();
        }
        const int index = (head + count) % cap();
        buf[index] = value;
        ++count;
    }

    T dequeue() {
        if (empty()) {
            return T();
        }
        T value = buf[head];
        buf[head] = T();
        head = (head + 1) % cap();
        --count;
        if (count == 0) {
            head = 0;
        }
        return value;
    }

    T& front() {
        return buf[head];
    }

    const T& front() const {
        return buf[head];
    }

    int size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }

    void clear() {
        while (!empty()) {
            dequeue();
        }
        head = 0;
        count = 0;
    }

private:
    DynArray<T> buf;
    int head;
    int count;

    int cap() const {
        return buf.size();
    }

    void reserve(int n) {
        while (buf.size() < n) {
            buf.push(T());
        }
    }

    void grow() {
        const int oldCap = cap();
        const int newCap = oldCap * 2;
        DynArray<T> next;
        for (int i = 0; i < newCap; ++i) {
            next.push(T());
        }
        for (int i = 0; i < count; ++i) {
            next[i] = buf[(head + i) % oldCap];
        }
        buf = next;
        head = 0;
    }
};
