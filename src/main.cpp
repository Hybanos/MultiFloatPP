#include <iostream>
#include <iomanip>

#include "all.hpp"

int main() {
    std::cout << std::setprecision(19);
    {
        MultiFloat<double, 1> a(1e0);
        MultiFloat<double, 1> b(1e30);

        MultiFloat<double, 1> c = a + b;
        std::cout << c[0] << std::endl;
        std::cout << "---" << std::endl;
    }

    {
        MultiFloat<double, 2> a(1e0, 0.0);
        MultiFloat<double, 2> b(1e30, 0.0);

        MultiFloat<double, 2> c = a + b;
        std::cout << c[0] << std::endl;
        std::cout << c[1] << std::endl;
        std::cout << "---" << std::endl;
    }

    {
        MultiFloat<double, 3> a(1e0, 0.0, 1e-30);
        MultiFloat<double, 3> b(1e30, 0.0, 0.0);

        MultiFloat<double, 3> c = a + b;
        std::cout << c[0] << std::endl;
        std::cout << c[1] << std::endl;
        std::cout << c[2] << std::endl;
        std::cout << "---" << std::endl;
    }

    {
        MultiFloat<double, 4> a(1e0, 0.0, 1e-30, 0.0);
        MultiFloat<double, 4> b(1e60, 1e30, 0.0, 0.0);

        MultiFloat<double, 4> c = a + b;
        std::cout << c[0] << std::endl;
        std::cout << c[1] << std::endl;
        std::cout << c[2] << std::endl;
        std::cout << c[3] << std::endl;
        std::cout << "---" << std::endl;
    }

    return 0;
}