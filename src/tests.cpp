#include <iostream>
#include <iomanip>
#include <random>
#include <stdfloat>
#include <limits>
#include <cmath>
#include <assert.h>
#include <string.h>

#include <gtest/gtest.h>
#include <gmp.h>
#include <mpfr.h>

#include "all.hpp"

template<typename T>
T frand() {
    static_assert(std::numeric_limits<T>::is_iec559,
                  "the FPAN algorithms assume IEEE 754 semantics");
    static std::mt19937 rng(12345);
    std::uniform_real_distribution<double> u(0.0, 1.0);
    std::uniform_int_distribution<int> e(std::numeric_limits<T>::min_exponent,
                                        std::numeric_limits<T>::max_exponent - 1);
    T v;
    do {
        v = (T) std::ldexp(1.0 + u(rng), e(rng));
    } while (!std::isfinite(v));  // mantissa may round up to 2^(max_exponent): retry
    return v;
}

// template <typename T>
// void to_float512(MultiFloat<T, 2> x, mpfr_t *y) {
//     mpfr_init2(y, 512);
//     mpfr_add_d(y, y, x[0], MPFR_RNDD);
//     mpfr_add_d(y, y, x[1], MPFR_RNDD);
// }

// template <typename T>
// void to_float512(MultiFloat<T, 3> x, mpfr_t *y) {
//     mpfr_init2(y, 512);
//     mpfr_add_d(y, y, x[0], MPFR_RNDD);
//     mpfr_add_d(y, y, x[1], MPFR_RNDD);
//     mpfr_add_d(y, y, x[2], MPFR_RNDD);
// }

// template <typename T>
// void to_float512(MultiFloat<T, 4> x, mpfr_t y) {
//     mpfr_init2(y, 512);
//     mpfr_add_d(y, y, x[0], MPFR_RNDD);
//     mpfr_add_d(y, y, x[1], MPFR_RNDD);
//     mpfr_add_d(y, y, x[2], MPFR_RNDD);
//     mpfr_add_d(y, y, x[3], MPFR_RNDD);
// }

#define MF_TEST_TYPES            \
    X(std::float16_t, FLOAT16)   \
    X(float, FLOAT)              \
    X(double, DOUBLE)            \
    X(std::float128_t, FLOAT128) \

#define X(TYPE, NAME)                                 \
TEST(CORRECTNESS, SINGLE_##NAME) {                    \
    for (int i = 0; i < 100000; i++) {                \
        TYPE a = frand<TYPE>();                       \
        TYPE b = frand<TYPE>();                       \
        TYPE c;                                       \
        MultiFloat<TYPE, 1> mfa(a);                   \
        MultiFloat<TYPE, 1> mfb(b);                   \
        MultiFloat<TYPE, 1> mfc;                      \
                                                      \
        c = a + b;                                    \
        mfc = mfa + mfb;                              \
        ASSERT_EQ(memcmp(&c, &mfc, sizeof(TYPE)), 0); \
                                                      \
        c = a * b;                                    \
        mfc = mfa * mfb;                              \
        ASSERT_EQ(memcmp(&c, &mfc, sizeof(TYPE)), 0); \
    }                                                 \
}
MF_TEST_TYPES
#undef X

// TEST(CORRECTNESS, test) {
//     for (int i = 0; i < 1000000; i++) {
//         mpfr_t ref;
//         mpfr_init2(ref, 512);
//         mpfr_set_d(ref, frand<double>(), MPFR_RNDD);
//         MultiFloat<double, 4> mfa;
//         MultiFloat<double, 4> mfb;
//         MultiFloat<double, 4> mfc;
//     }
// }
