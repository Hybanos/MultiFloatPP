#include <iostream>

#include "all.hpp"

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