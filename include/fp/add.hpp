#pragma once

#include <tuple>

#include "base.hpp"

template <typename T, int N>
constexpr multifloat<T, 1> multifloat<T, N>::operator+(multifloat<T, 1> _y) {
    return multifloat(_limbs[0] + _y[0]);
}

template <typename T, int N>
constexpr multifloat<T, 2> multifloat<T, N>::operator+(multifloat<T, 2> _y) {

    T x_0 = _limbs[0];
    T x_1 = _limbs[1];
    T y_0 = _y[0];
    T y_1 = _y[1];

    std::tie(x_0, y_0) = twosum(x_0, y_0);
    std::tie(x_1, y_1) = twosum(x_1, y_1);
    std::tie(x_0, x_1) = fasttwosum(x_0, x_1);
    y_0 = y_0 + y_1;
    y_0 = y_0 + x_1;

    std::tie(x_0, y_0) = fasttwosum(x_0, y_0);

    return multifloat(x_0, y_0);
}

template <typename T, int N>
constexpr multifloat<T, 3> multifloat<T, N>::operator+(multifloat<T, 3> _y) {

    T x_0 = _limbs[0];
    T x_1 = _limbs[1];
    T x_2 = _limbs[2];
    T y_0 = _y[0];
    T y_1 = _y[1];
    T y_2 = _y[2];

    std::tie(x_0, y_0) = twosum(x_0, y_0);
    std::tie(x_1, y_1) = twosum(x_1, y_1);
    std::tie(x_2, y_2) = twosum(x_2, y_2);
    std::tie(x_0, x_1) = fasttwosum(x_0, x_1);
    std::tie(y_1, x_2) = twosum(y_1, x_2);
    y_0 += y_2;

    std::tie(x_0, y_1) = fasttwosum(x_0, y_1);
    std::tie(y_0, x_1) = twosum(y_0, x_1);
    x_1 += x_2;

    std::tie(x_1, y_1) = twosum(x_1, y_1);
    std::tie(y_0, x_1) = twosum(y_0, x_1);
    std::tie(x_0, y_0) = fasttwosum(x_0, y_0);
    x_1 += y_1;

    std::tie(y_0, x_1) = fasttwosum(y_0, x_1);
    std::tie(x_0, y_0) = fasttwosum(x_0, y_0);
    std::tie(y_0, x_1) = fasttwosum(y_0, x_1);

    return multifloat(x_0, y_0, x_1);
}

template <typename T, int N>
constexpr multifloat<T, 4> multifloat<T, N>::operator+(multifloat<T, 4> _y) {

    T x_0 = _limbs[0];
    T x_1 = _limbs[1];
    T x_2 = _limbs[2];
    T x_3 = _limbs[3];
    T y_0 = _y[0];
    T y_1 = _y[1];
    T y_2 = _y[2];
    T y_3 = _y[3];

    std::tie(x_0, y_0) = twosum(x_0, y_0);
    std::tie(x_1, y_1) = twosum(x_1, y_1);
    std::tie(x_2, y_2) = twosum(x_2, y_2);
    std::tie(x_3, y_3) = twosum(x_3, y_3);
    std::tie(x_0, x_1) = fasttwosum(x_0, x_1);
    std::tie(y_1, x_2) = twosum(y_1, x_2);
    std::tie(y_2, x_3) = twosum(y_2, x_3);
    y_0 += y_3;

    std::tie(y_0, x_3) = twosum(y_0, x_3);
    std::tie(x_1, y_1) = fasttwosum(x_1, y_1);
    std::tie(x_2, y_2) = twosum(x_2, y_2);
    std::tie(x_0, x_1) = fasttwosum(x_0, x_1);
    std::tie(y_1, x_2) = fasttwosum(y_1, x_2);
    std::tie(y_0, y_1) = twosum(y_0, y_1);
    x_2 += y_2;

    std::tie(x_1, x_3) = fasttwosum(x_1, x_3);
    std::tie(y_0, x_1) = twosum(y_0, x_1);
    std::tie(y_1, x_2) = twosum(y_1, x_2);
    std::tie(x_0, y_0) = fasttwosum(x_0, y_0);
    std::tie(x_1, y_1) = twosum(x_1, y_1);
    x_2 += x_3;

    std::tie(y_0, x_1) = fasttwosum(y_0, x_1);
    std::tie(y_1, x_2) = twosum(y_1, x_2);
    std::tie(x_0, y_0) = fasttwosum(x_0, y_0);
    std::tie(x_1, y_1) = fasttwosum(x_1, y_1);
    std::tie(y_0, x_1) = fasttwosum(y_0, x_1);
    y_1 += x_2;

    std::tie(x_0, y_0) = fasttwosum(x_0, y_0);
    std::tie(x_1, y_1) = fasttwosum(x_1, y_1);
    std::tie(y_0, x_1) = fasttwosum(y_0, x_1);
    std::tie(x_1, y_1) = fasttwosum(x_1, y_1);

    return multifloat(x_0, y_0, x_1, y_1);
}

template <typename T, int N>
constexpr void multifloat<T, N>::operator+=(multifloat<T, N> y) {
    *this = *this + y;
}

template <typename T, int N>
constexpr multifloat<T, N> multifloat<T, N>::operator-() {
    multifloat<T, N> out;
    for (int i = 0; i < N; i++) out[i] = -_limbs[i];
    return out;
}