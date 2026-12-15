#pragma once

#include <utility>
#include <cmath>

template <typename T>
inline std::pair<T, T> twosum(T x, T y) {
    T s, x_eff, y_eff, d_x, d_y, e;

    s = x + y;
    x_eff = s - y;
    y_eff = s - x_eff;
    d_x = x - x_eff;
    d_y = y - y_eff;
    e = d_x + d_y;

    return {s, e};
}

template <typename T>
inline std::pair<T, T> fasttwosum(T x, T y) {
    T s, y_eff, e;

    s = x + y;
    y_eff = s - x;
    e = y - y_eff;

    return {s, e};
}

template <typename T>
inline std::pair<T, T> twoprod(T x, T y) {
    T p, e;

    p = x * y;
    e = std::fma(x, y, -p);

    return {p, e};
}