#pragma once
#include <gmp.h>
#include <mpfr.h>
#include <random>

#include "fp/rand.hpp"

template <int N>
struct mpfr_wrapper {

    mpfr_t x;
    mpfr_wrapper() {
        mpfr_init2(x, N);
    }
    mpfr_wrapper(const mpfr_wrapper<N> &y) {
        mpfr_init2(x, N);
        mpfr_set(x, y.x, MPFR_RNDD);
    }

    ~mpfr_wrapper() {
        mpfr_clear(x);
    }

    mpfr_wrapper<N> operator=(mpfr_wrapper<N> &y) { mpfr_set(x, y.x, MPFR_RNDD); return *this; }
    mpfr_wrapper(mpfr_wrapper&& y) { mpfr_init2(x, N); mpfr_swap(x, y.x); }
    mpfr_wrapper& operator=(mpfr_wrapper&& y) { mpfr_swap(x, y.x); return *this; }

    constexpr mpfr_wrapper<N> operator+ (mpfr_wrapper<N> y) { mpfr_wrapper a; mpfr_add(a.x, x, y.x, MPFR_RNDD); return a; }
    constexpr mpfr_wrapper<N> operator- (mpfr_wrapper<N> y) { mpfr_wrapper a; mpfr_sub(a.x, x, y.x, MPFR_RNDD); return a; }
    constexpr mpfr_wrapper<N> operator* (mpfr_wrapper<N> y) { mpfr_wrapper a; mpfr_mul(a.x, x, y.x, MPFR_RNDD); return a; }
    constexpr mpfr_wrapper<N> operator/ (mpfr_wrapper<N> y) { mpfr_wrapper a; mpfr_div(a.x, x, y.x, MPFR_RNDD); return a; }
    constexpr void            operator+=(mpfr_wrapper<N> y) { mpfr_add(x, x, y.x, MPFR_RNDD); }
    constexpr void            operator*=(mpfr_wrapper<N> y) { mpfr_mul(x, x, y.x, MPFR_RNDD); }

    double operator[](int i) { return mpfr_get_d(x, MPFR_RNDD); }
};

template <typename T> struct is_mpfr_wrapper : std::false_type {};
template <int N> struct is_mpfr_wrapper<mpfr_wrapper<N>> : std::true_type {};
template <typename T> inline constexpr bool is_mpfr_wrapper_v = is_mpfr_wrapper<T>::value;

template <typename T>
    requires is_mpfr_wrapper_v<T>
T frand() {
    static gmp_randstate_t& gmp_state = []() -> gmp_randstate_t& {
        static gmp_randstate_t s;
        gmp_randinit_default(s);
        gmp_randseed_ui(s, 12345);
        return s;
    }();
    static std::mt19937_64 rng(12345);

    T r;
    std::uniform_int_distribution<mpfr_exp_t> exp_dist(mpfr_get_emin(), mpfr_get_emax() - 1);
    std::uniform_int_distribution<int> sign_dist(0, 1);
    do {
        mpfr_urandomb(r.x, gmp_state);           // uniform in [0, 1), N-bit precision
        mpfr_add_ui(r.x, r.x, 1, MPFR_RNDN);     // [1, 2)
        mpfr_mul_2si(r.x, r.x, exp_dist(rng), MPFR_RNDN);
    } while (!mpfr_number_p(r.x));              // top of the exponent range can round up to inf: retry
    if (sign_dist(rng)) mpfr_neg(r.x, r.x, MPFR_RNDN);
    return r;
}