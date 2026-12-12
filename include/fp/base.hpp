#pragma once

template <typename T>
inline void twosum(T& x, T& y) {
    T s, x_eff, y_eff, d_x, d_y, e;

    s = x + y;
    x_eff = s - y;
    y_eff = s - x_eff;
    d_x = x - x_eff;
    d_y = y - y_eff;
    e = d_x + d_y;

    x = s;
    y = e;
}

template <typename T>
inline void fasttwosum(T& x, T& y) {
    T s, y_eff, e;

    s = x + y;
    y_eff = s - x;
    e = y - y_eff;

    x = s;
    y = e;
}

template <typename T>
inline void twoprod(T& x, T& y) {
    T p, e;

    p = x * y;
    e = x * y - p;

    x = p;
    y = e;
}