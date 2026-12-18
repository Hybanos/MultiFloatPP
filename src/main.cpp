#include <iostream>
#include <random>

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

int main() {

    // using T = double;
    using T = multifloat<float, 2>;

    multifloat<T, 2> a, b, c;
    for (int i = 0; i < 2; i++) {
        a[i] = frand<T>();
        b[i] = frand<T>();
    }

    c = a + b;

    std::cout << c[0][0] << std::endl;

    return 0;
}