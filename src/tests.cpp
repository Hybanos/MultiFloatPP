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

template <typename T>
void to_float512(MultiFloat<T, 2> x, mpfr_t y) {
    mpfr_set_d(y, 0.0, MPFR_RNDD);
    mpfr_add_d(y, y, x[0], MPFR_RNDD);
    mpfr_add_d(y, y, x[1], MPFR_RNDD);
}

template <typename T>
void to_float512(MultiFloat<T, 3> x, mpfr_t y) {
    mpfr_set_d(y, 0.0, MPFR_RNDD);
    mpfr_add_d(y, y, x[0], MPFR_RNDD);
    mpfr_add_d(y, y, x[1], MPFR_RNDD);
    mpfr_add_d(y, y, x[2], MPFR_RNDD);
}

template <typename T>
void to_float512(MultiFloat<T, 4> x, mpfr_t y) {
    mpfr_set_d(y, 0.0, MPFR_RNDD);
    mpfr_add_d(y, y, x[0], MPFR_RNDD);
    mpfr_add_d(y, y, x[1], MPFR_RNDD);
    mpfr_add_d(y, y, x[2], MPFR_RNDD);
    mpfr_add_d(y, y, x[3], MPFR_RNDD);
}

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

template <typename T, int size>
void mpfr_compare() {
    for (int i = 0; i < 100000; i++) {
        mpfr_t mpfra;
        mpfr_t mpfrb;
        mpfr_t mpfrc;
        mpfr_t tmp;
        mpfr_init2(mpfra, 512);
        mpfr_init2(mpfrb, 512);
        mpfr_init2(mpfrc, 512);
        mpfr_init2(tmp, 512);
        mpfr_set_d(mpfra, 0.0, MPFR_RNDD);
        mpfr_set_d(mpfrb, 0.0, MPFR_RNDD);
        mpfr_set_d(mpfrc, 0.0, MPFR_RNDD);
        mpfr_set_d(tmp, 0.0, MPFR_RNDD);
        T a1 = frand<T>();
        T a2 = frand<T>();
        T b1 = frand<T>();
        T b2 = frand<T>();
        MultiFloat<T, 2> mfa(a1, a2);
        MultiFloat<T, 2> mfb(b1, b2);
        MultiFloat<T, 2> mfc;
        // std::cout << a1 << " " << a2 << std::endl;
        // std::cout << b1 << " " << b2 << std::endl;

        mfa = renormalize(mfa);
        mfb = renormalize(mfb);

        // std::cout << a1 << " " << a2 << std::endl;
        // std::cout << b1 << " " << b2 << std::endl;
        // std::cout << std::endl;

        mpfr_add_d(mpfra, mpfra, a1, MPFR_RNDD);
        mpfr_add_d(mpfra, mpfra, a2, MPFR_RNDD);
        mpfr_add_d(mpfrb, mpfrb, b1, MPFR_RNDD);
        mpfr_add_d(mpfrb, mpfrb, b2, MPFR_RNDD);

        mfc = mfa + mfb;
        to_float512(mfc, tmp);
        if (mpfr_nan_p(tmp)) continue;
        mpfr_add(mpfrc, mpfra, mpfrb, MPFR_RNDD);

        mpfr_sub(tmp, mpfrc, tmp, MPFR_RNDD);
        mpfr_abs(mpfrc, mpfrc, MPFR_RNDD);
        mpfr_div(tmp, tmp, mpfrc, MPFR_RNDD);
        mpfr_set_d(mpfrc, std::pow(2, -(2 * std::numeric_limits<T>::digits - 1)), MPFR_RNDD);
        ASSERT_TRUE(mpfr_lessequal_p(tmp, mpfrc));

        mfc = mfa * mfb;
        to_float512(mfc, tmp);
        mpfr_mul(mpfrc, mpfra, mpfrb, MPFR_RNDD);
        if (mpfr_nan_p(tmp)) continue;
        if (mpfr_zero_p(tmp)) continue;
        // N == 2
        T lo = std::ldexp(1.0, std::numeric_limits<T>::min_exponent-1) + (2 - 1) * std::numeric_limits<T>::digits;
        T hi = std::numeric_limits<T>::max();
        if (!(mpfr_get_d(mpfrc, MPFR_RNDD) >= lo && mpfr_get_d(mpfrc, MPFR_RNDD) <= hi)) continue;

        // std::cout << a1 << " " << a2 << std::endl;
        // std::cout << b1 << " " << b2 << std::endl;
        // mpfr_out_str(stdout, 10, 0, mpfrc, MPFR_RNDD);
        // std::cout << std::endl;
        // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
        // std::cout << std::endl;
        mpfr_sub(tmp, mpfrc, tmp, MPFR_RNDD);
        mpfr_abs(mpfrc, mpfrc, MPFR_RNDD);
        mpfr_div(tmp, tmp, mpfrc, MPFR_RNDD);
        mpfr_set_d(mpfrc, std::pow(2, -(2 * std::numeric_limits<T>::digits - 3)), MPFR_RNDD);
        // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
        // std::cout << std::endl;
        ASSERT_TRUE(mpfr_lessequal_p(tmp, mpfrc));

        mpfr_clear(mpfra);
        mpfr_clear(mpfrb);
        mpfr_clear(mpfrc);
        mpfr_clear(tmp);
        mpfr_free_cache();
    }
}

TEST(CORRECTNESS, mpfr_compare) {
    mpfr_compare<double, 2>();
}
