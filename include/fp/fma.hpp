#pragma once

#include <tuple>

#include "base.hpp"

namespace std {

template <typename T, int N>
multifloat<T, N> fma(multifloat<T, N> a, multifloat<T, N> b, multifloat<T, N> c) {
    return a * b + c;
} 

} // namespace std