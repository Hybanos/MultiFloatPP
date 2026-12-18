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

using std::float16_t;
using std::float128_t;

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

template <typename T, int size>
void to_float512(MultiFloat<T, size> x, mpfr_t y) {
    mpfr_set_d(y, 0.0, MPFR_RNDD);
    for (int i = 0; i < size; i++) mpfr_add_d(y, y, x[i], MPFR_RNDD);
}

template <float128_t, int size>
void to_float512(MultiFloat<float128_t, size> x, mpfr_t y) {
    mpfr_t tmp;
    mpfr_init2(tmp, 512);
    for (int i = 0; i < size; i++) {
        mpfr_set_float128(tmp, x[i], MPFR_RNDD);
        mpfr_add(y, tmp, y, MPFR_RNDD);
    }
}

template <typename T, int size>
void mpfr_compare() {
    uint64_t N = 100000;
    uint64_t skipped_add = N;
    uint64_t skipped_mul = N;

    mpfr_t max_err_add, max_err_mul;
    mpfr_init2(max_err_add, 512);
    mpfr_init2(max_err_mul, 512);

    mpfr_set_d(max_err_add, 0.0, MPFR_RNDD);
    mpfr_set_d(max_err_mul, 0.0, MPFR_RNDD);

    for (int i = 0; i < N; i++) {
        mpfr_t mpfra, mpfrb, mpfrc, tmp;
        mpfr_init2(mpfra, 512);
        mpfr_init2(mpfrb, 512);
        mpfr_init2(mpfrc, 512);
        mpfr_init2(tmp, 512);
        mpfr_set_d(mpfra, 0.0, MPFR_RNDD);
        mpfr_set_d(mpfrb, 0.0, MPFR_RNDD);
        mpfr_set_d(mpfrc, 0.0, MPFR_RNDD);
        mpfr_set_d(tmp, 0.0, MPFR_RNDD);
        T a[size];
        T b[size];
        for (int i = 0; i < size; i++) a[i] = frand<T>();
        for (int i = 0; i < size; i++) b[i] = frand<T>();
        MultiFloat<T, size> mfa;
        MultiFloat<T, size> mfb;
        MultiFloat<T, size> mfc;

        for (int i = 0; i < size; i++) {
            mfa[i] = a[i];
            mfb[i] = b[i];

            mpfr_add_d(mpfra, mpfra, a[i], MPFR_RNDD);
            mpfr_add_d(mpfrb, mpfrb, b[i], MPFR_RNDD);
        }

        // std::cout << a1 << " " << a2 << std::endl;
        // std::cout << b1 << " " << b2 << std::endl;

        mfa = renormalize(mfa);
        mfb = renormalize(mfb);

        // std::cout << a1 << " " << a2 << std::endl;
        // std::cout << b1 << " " << b2 << std::endl;
        // std::cout << std::endl;

        const double lo = std::ldexp(1.0, std::numeric_limits<T>::min_exponent - 1
                                          + (size - 1) * std::numeric_limits<T>::digits);
        const double hi = std::numeric_limits<T>::max();

        mfc = mfa + mfb;
        to_float512(mfc, tmp);
        if (!mpfr_number_p(tmp)) continue;
        mpfr_add(mpfrc, mpfra, mpfrb, MPFR_RNDD);
        if (mpfr_zero_p(mpfrc)) continue;
        if (std::fabs(mpfr_get_d(mpfrc, MPFR_RNDD)) >= lo && std::fabs(mpfr_get_d(mpfrc, MPFR_RNDD)) <= hi) {
            mpfr_sub(tmp, mpfrc, tmp, MPFR_RNDD);
            mpfr_abs(mpfrc, mpfrc, MPFR_RNDD);
            mpfr_div(tmp, tmp, mpfrc, MPFR_RNDD);
            mpfr_set_d(mpfrc, std::pow(2, -(size * std::numeric_limits<T>::digits - 1)), MPFR_RNDD);
            ASSERT_TRUE(mpfr_lessequal_p(tmp, mpfrc));
            if (mpfr_greaterequal_p(tmp, max_err_add)) mpfr_set(max_err_add, tmp, MPFR_RNDD);
            skipped_add--;
        }

        mfc = mfa * mfb;
        to_float512(mfc, tmp);
        mpfr_mul(mpfrc, mpfra, mpfrb, MPFR_RNDD);
        if (mpfr_nan_p(tmp)) continue;
        if (mpfr_zero_p(tmp)) continue;
        if (std::fabs(mpfr_get_d(mpfrc, MPFR_RNDD)) >= lo && std::fabs(mpfr_get_d(mpfrc, MPFR_RNDD)) <= hi) {
            // std::cout << a1 << " " << a2 << std::endl;
            // std::cout << b1 << " " << b2 << std::endl;
            // mpfr_out_str(stdout, 10, 0, mpfrc, MPFR_RNDD);
            // std::cout << std::endl;
            // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
            // std::cout << std::endl;
            mpfr_sub(tmp, mpfrc, tmp, MPFR_RNDD);
            mpfr_abs(mpfrc, mpfrc, MPFR_RNDD);
            mpfr_div(tmp, tmp, mpfrc, MPFR_RNDD);
            mpfr_set_d(mpfrc, std::pow(2, -(size * std::numeric_limits<T>::digits - 3)), MPFR_RNDD);
            // mpfr_out_str(stdout, 10, 0, mpfrc, MPFR_RNDD);
            // std::cout << std::endl;
            // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
            // std::cout << std::endl;
            ASSERT_TRUE(mpfr_lessequal_p(tmp, mpfrc));
            if (mpfr_greaterequal_p(tmp, max_err_mul)) mpfr_set(max_err_mul, tmp, MPFR_RNDD);
            skipped_mul--;
        }

        mpfr_clear(mpfra);
        mpfr_clear(mpfrb);
        mpfr_clear(mpfrc);
        mpfr_clear(tmp);
        mpfr_free_cache();
    }

    std::cout << "max error add: " << mpfr_get_d(max_err_add, MPFR_RNDD) << " " << skipped_add << " skipped." << std::endl;
    std::cout << "max error mul: " << mpfr_get_d(max_err_mul, MPFR_RNDD) << " " << skipped_mul << " skipped." << std::endl;
}

#define TEST_CORR(TYPE, SIZE) TEST(TYPE##_CORRECTNESS, SIZE) { mpfr_compare<TYPE, SIZE>(); }

TEST_CORR(float16_t, 1)
TEST_CORR(float16_t, 2)
TEST_CORR(float16_t, 3)
TEST_CORR(float16_t, 4)

TEST_CORR(float, 1)
TEST_CORR(float, 2)
TEST_CORR(float, 3)
TEST_CORR(float, 4)

TEST_CORR(double, 1)
TEST_CORR(double, 2)
TEST_CORR(double, 3)
TEST_CORR(double, 4)

TEST_CORR(float128_t, 1)
TEST_CORR(float128_t, 2)
TEST_CORR(float128_t, 3)
TEST_CORR(float128_t, 4)