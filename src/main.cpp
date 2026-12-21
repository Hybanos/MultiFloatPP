#include <iostream>

#include "all.hpp"
#include "common/benchutils.hpp"

#include <cstdint>
#include <unistd.h>
#include <sys/syscall.h>
#include <linux/perf_event.h>

int main() {

    using T = long double;
    // using T = multifloat<float, 2>;

    multifloat<T, 2> a, b, c;
    for (int i = 0; i < 2; i++) {
        a[i] = frand<T>();
        b[i] = frand<T>();
    }

    c = a + b;


    bench_clock clock;

    std::cout << c[0] << std::endl;

    return 0;
}