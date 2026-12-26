#include <iostream>

#include "all.hpp"
#include "common/benchutils.hpp"

#include <cstdint>
#include <unistd.h>
#include <sys/syscall.h>
#include <linux/perf_event.h>
#include <meta>

#include <gmp.h>
#include <mpfr.h>

int main() {

    using T = long double;
    // using T = multifloat<float, 2>;

    // multifloat<T, 2> a, b, c;
    // for (int i = 0; i < 2; i++) {
    //     a[i] = frand<T>();
    //     b[i] = frand<T>();
    // }
    // c = a + b;
    // std::cout << c[0] << std::endl;

    bench_clock clock;

    mpfr_t a, b, c;
    int size = 64;
    mpfr_init2(a, size);
    mpfr_init2(b, size);
    mpfr_init2(c, size);

    int n = 1000000;
    for (int j = 0; j < 10; j++) {
        mpfr_set_d(a, frand<double>(), MPFR_RNDD);
        mpfr_set_d(b, 1.0, MPFR_RNDD);
        mpfr_set_d(c, frand<double>(), MPFR_RNDD);
        auto tic = clock.get_cycles();
        for (int i = 0; i < n; i++) {
            mpfr_mul(a, a, b, MPFR_RNDD);
        }
        auto tac = clock.get_cycles();

        std::cout << (double) (tac - tic) / n << std::endl;
    }

    mpfr_out_str(stdout, 10, 0, a, MPFR_RNDD);


    return 0;
}