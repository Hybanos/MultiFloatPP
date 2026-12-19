#pragma once

#include <utility>
#include <cmath>

#include "multifloat.hpp"

namespace std {

template <typename T, int N>
constexpr bool isfinite(multifloat<T, N> x) { return x.isfinite(); }

template <typename T, int N>
struct numeric_limits<multifloat<T, N>> {
    static constexpr int digits = std::numeric_limits<T>::digits * N;
    static constexpr int max_exponent = std::numeric_limits<T>::max_exponent;
    static constexpr int min_exponent = std::numeric_limits<T>::min_exponent - (N - 1) * numeric_limits<T>::digits;

    static constexpr multifloat<T, N> max() {
        multifloat<T, N> out;
        for (int i = 0; i < N; i++) out[i] = 0;
        out[0] = numeric_limits<T>::max();
        return out;
    }

    static constexpr multifloat<T, N> min() {
        multifloat<T, N> out;
        for (int i = 0; i < N; i++) out[i] = 0;
        out[0] = numeric_limits<T>::min();
        return out;
    }
};

template <typename T, int N>
multifloat<T, N> fma(multifloat<T, N> a, multifloat<T, N> b, multifloat<T, N> c) {
    return a * b + c;
}

} // namespace std

template <typename T>
constexpr std::pair<T, T> twosum(T x, T y) {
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
constexpr std::pair<T, T> fasttwosum(T x, T y) {
    T s, y_eff, e;

    s = x + y;
    y_eff = s - x;
    e = y - y_eff;

    return {s, e};
}

template <typename T>
constexpr std::pair<T, T> twoprod(T x, T y) {
    T p, e;

    p = x * y;
    e = std::fma(x, y, -p);

    return {p, e};
}

template <typename T, int N>
constexpr multifloat<T, N> renorm_pass(multifloat<T, N> x) {
    multifloat<T, N> ret = x;

    for (int i = 0; i < N - 1; i += 2) {
        std::tie(ret[i], ret[i+1]) = twosum(ret[i], ret[i+1]);
    }

    for (int i = 1; i < N - 1; i += 2) {
        std::tie(ret[i], ret[i+1]) = twosum(ret[i], ret[i+1]);
    }

    return ret;
}

template <typename T, int N>
constexpr multifloat<T, N> renormalize(multifloat<T, N> x) {
    if constexpr (!std::is_floating_point_v<T>) {
        for (int i = 0; i < N; i++) x[i] = renormalize(x[i]);
    }

    T total;
    for (int i = N - 1; i >= 0; i--) total += x[i];
    if (!std::isfinite(total)) {
        multifloat<T, N> out;
        for (int i = 0; i < N; i++) out[i] = total;
        return out;
    }
    while (true) {
        multifloat<T, N> next = renorm_pass(x);
        // NaN limbs never compare equal, so also stop when a limb went non-finite
        // (partial overflow inside a pass even though `total` was finite)
        bool finite = true;
        for (int i = 0; i < N; i++) if (!std::isfinite(next[i])) finite = false;
        if (next == x || !finite) return next;
        x = next;
    }
}