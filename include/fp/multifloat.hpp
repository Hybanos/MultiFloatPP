#pragma once

#include <tuple>

#include "base.hpp"

template <typename T, int size>
class MultiFloat {
    private:
        T _x[size];

    public:
        MultiFloat() {}
        template <typename... Args>
        MultiFloat(Args... args) : _x{args...} {}
        MultiFloat(std::array<T, size> arr) : _x{arr} {}
        T& operator[](size_t i) { return _x[i]; }

        MultiFloat<T, 1> operator+(MultiFloat<T, 1> y);
        MultiFloat<T, 2> operator+(MultiFloat<T, 2> y);
        MultiFloat<T, 3> operator+(MultiFloat<T, 3> y);
        MultiFloat<T, 4> operator+(MultiFloat<T, 4> y);

        MultiFloat<T, 1> operator*(MultiFloat<T, 1> y);
        MultiFloat<T, 2> operator*(MultiFloat<T, 2> y);
        MultiFloat<T, 3> operator*(MultiFloat<T, 3> y);
        MultiFloat<T, 4> operator*(MultiFloat<T, 4> y);
};

template <typename T, int size>
inline MultiFloat<T, size> vecsum(MultiFloat<T, size> x) {
    T s[size];
    T e[size];

    s[size-1] = x[size-1];

    for (int i = size - 2; i >= 0; i--) {
        std::tie(s[i], e[i+1]) = twosum(x[i], s[i+1]);
    }

    e[0] = s[0];
    return MultiFloat<T, size>(e);
}

template <typename T, int size>
inline MultiFloat<T, size> vecsumerrbranch(MultiFloat<T, size> e) {
    T f[size] = {};
    T eps = e[0];
    int j = 0;

    auto pack = [&]() {
        MultiFloat<T, size> out;
        for (int k = 0; k < size; k++) {
            out[k] = f[k];
        }
        return out;
    };

    for (int i = 0; i < size - 1; i++) {
        std::tie(f[j], eps) = twosum(eps, e[i + 1]);
        if (eps != 0) {
            if (j >= size - 1) {
                return pack();
            }
            j++;
        } else {
            eps = f[j];
        }
    }

    return pack();
}

template <typename T, int size>
inline MultiFloat<T, size> vecsumerr(MultiFloat<T, size> f) {
    T g[size];
    T rho = f[0];

    for (int i = 0; i < size - 1; i++) {
        std::tie(g[i], rho) = twosum(rho, f[i + 1]);
    }
    g[size - 1] = rho;

    MultiFloat<T, size> out;
    for (int k = 0; k < size; k++) {
        out[k] = g[k];
    }
    return out;
}

template <typename T, int size>
inline void renormalize(MultiFloat<T, size> &x) {
    MultiFloat<T, size> e = vecsum(x);

}