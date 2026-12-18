#pragma once

#include <tuple>

#include "base.hpp"

template <typename T, int N>
constexpr multifloat<T, 1> multifloat<T, N>::operator*(multifloat<T, 1> _y) {
    return multifloat(_limbs[0] * _y[0]);
}

template <typename T, int N>
constexpr multifloat<T, 2> multifloat<T, N>::operator*(multifloat<T, 2> _y) {

    T x_0 = _limbs[0];
    T x_1 = _limbs[1];
    T y_0 = _y[0];
    T y_1 = _y[1];

    T p_00, p_01, p_10;
    T e_00, e_01, e_10;

    std::tie(p_00, e_00) = twoprod(x_0, y_0);
    p_01 = x_0 * y_1;
    p_10 = x_1 * y_0;

    p_01 = p_01 + p_10;
    e_00 = e_00 + p_01;
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);

    return multifloat(p_00, e_00);
}

template <typename T, int N>
constexpr multifloat<T, 3> multifloat<T, N>::operator*(multifloat<T, 3> _y) {

    T x_0 = _limbs[0];
    T x_1 = _limbs[1];
    T x_2 = _limbs[2];
    T y_0 = _y[0];
    T y_1 = _y[1];
    T y_2 = _y[2];

    T p_00, e_00, p_01, e_01, p_10, e_10;
    T p_02, p_11, p_20;

    std::tie(p_00, e_00) = twoprod(x_0, y_0);
    std::tie(p_01, e_01) = twoprod(x_0, y_1);
    std::tie(p_10, e_10) = twoprod(x_1, y_0);
    p_02 = x_0 * y_2;
    p_11 = x_1 * y_1;
    p_20 = x_2 * y_0;

    std::tie(p_01, p_10) = twosum(p_01, p_10);
    std::tie(e_01, e_10) = twosum(e_01, e_10);
    std::tie(p_02, p_20) = twosum(p_02, p_20);
    std::tie(e_00, p_01) = twosum(e_00, p_01);
    std::tie(p_02, p_11) = twosum(p_02, p_11);
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);
    std::tie(p_01, p_10) = fasttwosum(p_01, p_10);
    std::tie(e_01, p_02) = twosum(e_01, p_02);
    std::tie(p_01, e_01) = twosum(p_01, e_01);
    std::tie(e_00, p_01) = twosum(e_00, p_01);
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);
    std::tie(e_00, p_01) = fasttwosum(e_00, p_01);
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);

    return multifloat(p_00, e_00, p_01);
}

template <typename T, int N>
constexpr multifloat<T, 4> multifloat<T, N>::operator*(multifloat<T, 4> _y) {

    T x_0 = _limbs[0];
    T x_1 = _limbs[1];
    T x_2 = _limbs[2];
    T x_3 = _limbs[3];
    T y_0 = _y[0];
    T y_1 = _y[1];
    T y_2 = _y[2];
    T y_3 = _y[3];

    T p_00, e_00, p_01, e_01, p_10, e_10;
    T p_02, e_02, p_11, e_11, p_20, e_20;
    T p_03, p_12, p_21, p_30;

    std::tie(p_00, e_00) = twoprod(x_0, y_0);
    std::tie(p_01, e_01) = twoprod(x_0, y_1);
    std::tie(p_10, e_10) = twoprod(x_1, y_0);
    std::tie(p_02, e_02) = twoprod(x_0, y_2);
    std::tie(p_11, e_11) = twoprod(x_1, y_1);
    std::tie(p_20, e_20) = twoprod(x_2, y_0);
    p_03 = x_0 * y_3;
    p_12 = x_1 * y_2;
    p_21 = x_2 * y_1;
    p_30 = x_3 * y_0;

    std::tie(p_01, p_10) = twosum(p_01, p_10);
    std::tie(e_01, e_10) = twosum(e_01, e_10);
    std::tie(p_02, p_20) = twosum(p_02, p_20);
    std::tie(e_02, e_20) = twosum(e_02, e_20);
    std::tie(p_03, p_30) = twosum(p_03, p_30);
    std::tie(p_12, p_21) = twosum(p_12, p_21);
    std::tie(e_00, p_01) = twosum(e_00, p_01);
    std::tie(e_01, p_11) = twosum(e_01, p_11);
    std::tie(e_10, e_02) = twosum(e_10, e_02);
    std::tie(p_20, e_11) = twosum(p_20, e_11);
    std::tie(p_03, p_12) = twosum(p_03, p_12);
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);
    std::tie(p_01, p_10) = fasttwosum(p_01, p_10);
    std::tie(e_01, p_02) = twosum(e_01, p_02);
    std::tie(e_10, p_03) = twosum(e_10, p_03);
    std::tie(p_11, p_20) = twosum(p_11, p_20);
    std::tie(p_01, e_01) = twosum(p_01, e_01);
    std::tie(p_10, p_11) = fasttwosum(p_10, p_11);
    std::tie(e_10, p_02) = twosum(e_10, p_02);
    std::tie(p_10, e_01) = twosum(p_10, e_01);
    std::tie(p_01, p_10) = twosum(p_01, p_10);
    std::tie(e_00, p_01) = twosum(e_00, p_01);
    std::tie(p_10, e_10) = twosum(p_10, e_10);
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);
    std::tie(p_01, p_10) = twosum(p_01, p_10);
    std::tie(e_00, p_01) = twosum(e_00, p_01);
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);
    std::tie(p_01, p_10) = fasttwosum(p_01, p_10);
    std::tie(e_00, p_01) = fasttwosum(e_00, p_01);
    std::tie(p_00, e_00) = fasttwosum(p_00, e_00);
    std::tie(p_01, p_10) = fasttwosum(p_01, p_10);
    std::tie(e_00, p_01) = fasttwosum(e_00, p_01);
    std::tie(p_01, p_10) = fasttwosum(p_01, p_10);

    return multifloat(p_00, e_00, p_01, p_10);
}