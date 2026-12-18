#pragma once

#include <utility>
#include <cmath>

#include "multifloat.hpp"

namespace std {
    template <typename T, int N>
    constexpr bool isfinite(multifloat<T, N> x) { return x.isfinite(); }
} // namespace std

template <typename T>
constexpr std::pair<T, T> twosum(T x, T y) {
    T s, x_eff, y_eff, d_x, d_y, e;

    s = x + y;
    if (!std::isfinite(s)) return {s, T(0)};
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
    if (!std::isfinite(s)) return {s, T(0)};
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
constexpr multifloat<T, N> renorm_pass(multifloat<T, N> _limbs) {
    multifloat<T, N> ret = _limbs;

    for (int i = 0; i < N - 1; i += 2) {
        std::tie(ret[i], ret[i+1]) = twosum(ret[i], ret[i+1]);
    }

    for (int i = 1; i < N - 1; i += 2) {
        std::tie(ret[i], ret[i+1]) = twosum(ret[i], ret[i+1]);
    }

    return ret;
}

template <typename T, int N>
constexpr multifloat<T, N> renormalize(multifloat<T, N> _limbs) {
    T total = 0;
    for (int i = N - 1; i >= 0; i--) total += _limbs[i];
    if (!std::isfinite(total)) {
        multifloat<T, N> out;
        for (int i = 0; i < N; i++) out[i] = total;
        return out;
    }
    while (true) {
        multifloat<T, N> next = renorm_pass(_limbs);
        // NaN limbs never compare equal, so also stop when a limb went non-finite
        // (partial overflow inside a pass even though `total` was finite)
        bool finite = true;
        for (int i = 0; i < N; i++) if (!std::isfinite(next[i])) finite = false;
        if (next == _limbs || !finite) return next;
        _limbs = next;
    }
}
