#pragma once

struct Helpers {
    template <typename T>
    static void swapValues(T& a, T& b) {
        T temp = a;
        a = b;
        b = temp;
    }

    template <typename T>
    static T minOf(const T& a, const T& b) {
        return a < b ? a : b;
    }

    template <typename T>
    static T maxOf(const T& a, const T& b) {
        return a > b ? a : b;
    }

    static int absOf(int value) {
        return value < 0 ? -value : value;
    }
};
