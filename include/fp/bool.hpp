#pragma once

#include "multifloat.hpp"

template <typename T, int N>
constexpr bool multifloat<T, N>::operator==(multifloat<T, 1> _y) {
    return _limbs[0] == _y[0]; 
}

template <typename T, int N>
constexpr bool multifloat<T, N>::operator==(multifloat<T, 2> _y) {
    return _limbs[0] == _y[0] && 
           _limbs[1] == _y[1];
}

template <typename T, int N>
constexpr bool multifloat<T, N>::operator==(multifloat<T, 3> _y) {
    return _limbs[0] == _y[0] &&
           _limbs[1] == _y[1] &&
           _limbs[2] == _y[2];
}

template <typename T, int N>
constexpr bool multifloat<T, N>::operator==(multifloat<T, 4> _y) {
    return _limbs[0] == _y[0] &&
           _limbs[1] == _y[1] &&
           _limbs[2] == _y[2] &&
           _limbs[3] == _y[3];
}

template <typename T, int N>
constexpr bool multifloat<T, N>::isfinite() {
    for (int i = 0; i < N; i++) if (!std::isfinite(_limbs[i])) return false; 
    return true;
}