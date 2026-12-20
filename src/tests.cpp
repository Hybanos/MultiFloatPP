#include <iostream>
#include <iomanip>
#include <random>
#include <stdfloat>
#include <limits>
#include <cmath>
#include <assert.h>
#include <string.h>

#define MPFR_WANT_FLOAT128
#include <gtest/gtest.h>
#include <gmp.h>
#include <mpfr.h>

#include "all.hpp"

using std::float16_t;
using std::float128_t;

#define MPFR_BITS 1024

template <typename T, int N, int M>
void to_float512(multifloat<multifloat<T, N>, M> x, mpfr_t y) {
    mpfr_set_d(y, 0.0, MPFR_RNDD);
    for (int i = 0; i < M; i++) {
        mpfr_t tmp;
        mpfr_init2(tmp, MPFR_BITS);
        to_float512(x[i], tmp);
        mpfr_add(y, y, tmp, MPFR_RNDD); 
    }
}

template <typename T, int N>
void to_float512(multifloat<T, N> x, mpfr_t y) {
    mpfr_set_d(y, 0.0, MPFR_RNDD);
    mpfr_t tmp;
    mpfr_init2(tmp, MPFR_BITS);
    for (int i = 0; i < N; i++) {
        mpfr_set_float128(tmp, x[i], MPFR_RNDD);
        mpfr_add(y, y, tmp, MPFR_RNDD);
    }
    mpfr_clear(tmp);
}

void to_float512(float128_t x, mpfr_t y) {
    mpfr_set_d(y, 0.0, MPFR_RNDD);
    mpfr_set_float128(y, (mpfr_float128) x, MPFR_RNDD);
}

template <typename T, int N>
void mpfr_compare() {
    uint64_t NITER = 10000;
    uint64_t skipped_add = NITER;
    uint64_t skipped_mul = NITER;

    mpfr_t max_err_add, max_err_mul;
    mpfr_init2(max_err_add, MPFR_BITS);
    mpfr_init2(max_err_mul, MPFR_BITS);

    mpfr_set_d(max_err_add, 0.0, MPFR_RNDD);
    mpfr_set_d(max_err_mul, 0.0, MPFR_RNDD);

    mpfr_t mpfra, mpfrb, mpfrc, mpfrc_abs, tmp, hi, lo;
    mpfr_init2(mpfra, MPFR_BITS);
    mpfr_init2(mpfrb, MPFR_BITS);
    mpfr_init2(mpfrc, MPFR_BITS);
    mpfr_init2(mpfrc_abs, MPFR_BITS);
    mpfr_init2(tmp, MPFR_BITS);
    mpfr_init2(lo, MPFR_BITS);
    mpfr_init2(hi, MPFR_BITS);

    for (int i = 0; i < NITER; i++) {
        mpfr_set_d(mpfra, 0.0, MPFR_RNDD);
        mpfr_set_d(mpfrb, 0.0, MPFR_RNDD);
        mpfr_set_d(mpfrc, 0.0, MPFR_RNDD);
        mpfr_set_d(mpfrc_abs, 0.0, MPFR_RNDD);
        mpfr_set_d(tmp, 0.0, MPFR_RNDD);
        T a[N];
        T b[N];
        for (int i = 0; i < N; i++) a[i] = frand<T>();
        for (int i = 0; i < N; i++) b[i] = frand<T>();
        multifloat<T, N> mfa;
        multifloat<T, N> mfb;
        multifloat<T, N> mfc;

        for (int i = 0; i < N; i++) {
            mfa[i] = a[i];
            mfb[i] = b[i];

            to_float512(a[i], tmp);
            mpfr_add(mpfra, mpfra, tmp, MPFR_RNDD);
            to_float512(b[i], tmp);
            mpfr_add(mpfrb, mpfrb, tmp, MPFR_RNDD);
        }

        // std::cout << a1 << " " << a2 << std::endl;
        // std::cout << b1 << " " << b2 << std::endl;

        mfa = renormalize(mfa);
        mfb = renormalize(mfb);

        // std::cout << a1 << " " << a2 << std::endl;
        // std::cout << b1 << " " << b2 << std::endl;
        // std::cout << std::endl;

        to_float512(std::numeric_limits<T>::max(), hi);
        to_float512(std::ldexp(1.0, std::numeric_limits<T>::min_exponent - 1 + (multifloat<T, N>::n_limbs() - 1) * std::numeric_limits<T>::digits), lo);

        mfc = mfa + mfb;
        to_float512(mfc, tmp);
        mpfr_add(mpfrc, mpfra, mpfrb, MPFR_RNDD);
        if (!mpfr_number_p(tmp)) continue;
        if (mpfr_zero_p(mpfrc)) continue;
        mpfr_abs(mpfrc_abs, mpfrc, MPFR_RNDD);
        if (mpfr_greaterequal_p(mpfrc_abs, lo) && mpfr_lessequal_p(mpfrc_abs, hi)) {
            // mpfr_out_str(stdout, 10, 0, mpfrc, MPFR_RNDD);
            // std::cout << std::endl;
            // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
            // std::cout << std::endl;
            mpfr_sub(tmp, mpfrc, tmp, MPFR_RNDD);
            mpfr_abs(mpfrc, mpfrc, MPFR_RNDD);
            mpfr_div(tmp, tmp, mpfrc, MPFR_RNDD);
            mpfr_set_float128(mpfrc, std::pow(2, -(std::numeric_limits<T>::digits - 1)), MPFR_RNDD);
            // mpfr_out_str(stdout, 10, 0, mpfrc, MPFR_RNDD);
            // std::cout << std::endl;
            // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
            // std::cout << std::endl;
            ASSERT_TRUE(mpfr_lessequal_p(tmp, mpfrc));
            if (mpfr_greaterequal_p(tmp, max_err_add)) mpfr_set(max_err_add, tmp, MPFR_RNDD);
            skipped_add--;
        }

        mfc = mfa * mfb;
        to_float512(mfc, tmp);
        mpfr_mul(mpfrc, mpfra, mpfrb, MPFR_RNDD);
        if (mpfr_nan_p(tmp)) continue;
        if (mpfr_zero_p(tmp)) continue;
        mpfr_abs(mpfrc_abs, mpfrc, MPFR_RNDD);
        if (mpfr_greaterequal_p(mpfrc_abs, lo) && mpfr_lessequal_p(mpfrc_abs, hi)) {
            // mpfr_out_str(stdout, 10, 0, mpfrc, MPFR_RNDD);
            // std::cout << std::endl;
            // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
            // std::cout << std::endl;
            mpfr_sub(tmp, mpfrc, tmp, MPFR_RNDD);
            mpfr_abs(mpfrc, mpfrc, MPFR_RNDD);
            mpfr_div(tmp, tmp, mpfrc, MPFR_RNDD);
            mpfr_set_float128(mpfrc, std::pow(2, -(std::numeric_limits<T>::digits - 3)), MPFR_RNDD);
            // mpfr_out_str(stdout, 10, 0, mpfrc, MPFR_RNDD);
            // std::cout << std::endl;
            // mpfr_out_str(stdout, 10, 0, tmp, MPFR_RNDD);
            // std::cout << std::endl;
            ASSERT_TRUE(mpfr_lessequal_p(tmp, mpfrc));
            if (mpfr_greaterequal_p(tmp, max_err_mul)) mpfr_set(max_err_mul, tmp, MPFR_RNDD);
            skipped_mul--;
        }
        // std::cout << std::endl;
    }

    mpfr_clear(mpfra);
    mpfr_clear(mpfrb);
    mpfr_clear(mpfrc);
    mpfr_clear(mpfrc_abs);
    mpfr_clear(tmp);
    mpfr_clear(lo);
    mpfr_clear(hi);
    mpfr_free_cache();

    // std::cout << "max error add: " << mpfr_get_d(max_err_add, MPFR_RNDD) << " " << skipped_add << " skipped." << std::endl;
    // std::cout << "max error mul: " << mpfr_get_d(max_err_mul, MPFR_RNDD) << " " << skipped_mul << " skipped." << std::endl;

    std::cout << "max error add: ";
    mpfr_out_str(stdout, 10, 8, max_err_add, MPFR_RNDD);
    std::cout << " " << skipped_add << " skipped." << std::endl;

    std::cout << "max error mul: ";
    mpfr_out_str(stdout, 10, 8, max_err_mul, MPFR_RNDD);
    std::cout << " " << skipped_mul << " skipped." << std::endl;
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

TEST(LONG_DOUBLE_CORRECTNESS, 1) { mpfr_compare<long double, 1>(); }
TEST(LONG_DOUBLE_CORRECTNESS, 2) { mpfr_compare<long double, 2>(); }
TEST(LONG_DOUBLE_CORRECTNESS, 3) { mpfr_compare<long double, 3>(); }
TEST(LONG_DOUBLE_CORRECTNESS, 4) { mpfr_compare<long double, 4>(); }

TEST_CORR(float128_t, 1)
TEST_CORR(float128_t, 2)
TEST_CORR(float128_t, 3)
TEST_CORR(float128_t, 4)

// TEST(weirdo_CORECTNESS, 2) { mpfr_compare<multifloat<double, 2>,  2>(); }