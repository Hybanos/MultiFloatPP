#pragma once

#include <random>
#include <limits>
#include <cmath>
#include <type_traits>
#include <mpfr.h>

#include "multifloat.hpp"

template<typename T>
T frand() {
    if constexpr (!std::is_floating_point_v<T>) {
        T t;
        for (int i = 0; i < T::n_limbs(); i++) t[i] = frand<typename T::limb_type>();
        return t;
    } else {
        static std::mt19937 rng(12345);
        std::uniform_real_distribution<double> u(0.0, 1.0);
        std::uniform_int_distribution<int> e(std::numeric_limits<T>::min_exponent,
                                            std::numeric_limits<T>::max_exponent - 1);
        std::uniform_int_distribution<int> s(0, 1);
        T v;
        do {
            v = (T) std::ldexp(1.0 + u(rng), e(rng));
        } while (!std::isfinite(v));  // mantissa may round up to 2^(max_exponent): retry
        return s(rng) ? -v : v;        // random sign (v is never zero here, so no -0.0)
    }
}