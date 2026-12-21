#include <iostream>
#include <vector>
#include <stdfloat>

#include "all.hpp"

#define N 10011
#define RUNS 11

double in;
double out;

bench_clock bc;

template <typename T>
int bitsize() { 
         if constexpr (std::is_same_v<T, std::float16_t>) return 16;
    else if constexpr (std::is_same_v<T, float>) return 32;
    else if constexpr (std::is_same_v<T, double>) return 64;
    else if constexpr (std::is_same_v<T, long double>) return 80;
    else if constexpr (std::is_same_v<T, std::float128_t>) return 128;
}

void stats(std::vector<double> &vals) {
    double avg;
    double min = 999999;
    double max = 0;

    double sigmas = 0;

    for (int i = 0; i < RUNS; i++) {
        avg += vals[i];
        if (vals[i] < min) min = vals[i];
        if (vals[i] > max) max = vals[i];
    }
    avg /= RUNS;

    for (int i = 0; i < RUNS; i++) { sigmas += std::pow(vals[i] - avg, 2); }
    sigmas = std::sqrt(sigmas / RUNS);

    std::cout << "avg: " << avg << " min: " << min << " max: " << max << " dev: " << sigmas << std::endl;
}

template <typename T>
void bench_add() {
    T a = in;
    T b = in;
    std::vector<double> vals(RUNS);

    for (int i = 0; i < N; i++) a *= b;
    for (int i = 0; i < RUNS; i++) {
        auto t1 = bc.get_cycles();
        for (int j = 0; j < N; j++) {
            a += b; a += b; a += b; a += b; a += b;
            a += b; a += b; a += b; a += b; a += b;
            a += b; a += b; a += b; a += b; a += b;
            a += b; a += b; a += b; a += b; a += b;
            a += b; a += b; a += b; a += b; a += b;
        }
        auto t2 = bc.get_cycles();
        
        vals[i] = (double) (t2 - t1) / (N * 25);
    }

    stats(vals);

    if constexpr (std::is_floating_point_v<T>) out += a; else out += a[0];
}

template <typename T>
void bench_mul() {
    T a = in;
    T b = in;
    std::vector<double> vals(RUNS);

    for (int i = 0; i < N; i++) a *= b;
    for (int i = 0; i < RUNS; i++) {
        auto t1 = bc.get_cycles();
        for (int j = 0; j < N; j++) {
            a *= b; a *= b; a *= b; a *= b; a *= b;
            a *= b; a *= b; a *= b; a *= b; a *= b;
            a *= b; a *= b; a *= b; a *= b; a *= b;
            a *= b; a *= b; a *= b; a *= b; a *= b;
            a *= b; a *= b; a *= b; a *= b; a *= b;
        }
        auto t2 = bc.get_cycles();
        
        vals[i] = (double) (t2 - t1) / (N * 25);
    }

    stats(vals);

    if constexpr (std::is_floating_point_v<T>) out += a; else out += a[0];
}

template <typename T>
void runbench() {
    std::cout << "ADD" << " FP" << bitsize<T>() << "   "; bench_add<T>();
    std::cout << "ADD" << " FP" << bitsize<T>() << "x1 "; bench_add<multifloat<T, 1>>();
    std::cout << "ADD" << " FP" << bitsize<T>() << "x2 "; bench_add<multifloat<T, 2>>();
    std::cout << "ADD" << " FP" << bitsize<T>() << "x3 "; bench_add<multifloat<T, 3>>();
    std::cout << "ADD" << " FP" << bitsize<T>() << "x4 "; bench_add<multifloat<T, 4>>();
    std::cout << "MUL" << " FP" << bitsize<T>() << "   "; bench_mul<T>();
    std::cout << "MUL" << " FP" << bitsize<T>() << "x1 "; bench_mul<multifloat<T, 1>>();
    std::cout << "MUL" << " FP" << bitsize<T>() << "x2 "; bench_mul<multifloat<T, 2>>();
    std::cout << "MUL" << " FP" << bitsize<T>() << "x3 "; bench_mul<multifloat<T, 3>>();
    std::cout << "MUL" << " FP" << bitsize<T>() << "x4 "; bench_mul<multifloat<T, 4>>();
    std::cout << std::endl;
}

int main(int argc, char* argv[]) {

    in = std::stod(argv[1]);

    std::cout << "WARMUP" << std::endl;
    bench_mul<multifloat<double, 4>>();
    bench_mul<multifloat<double, 4>>();
    bench_mul<multifloat<double, 4>>();
    bench_mul<multifloat<double, 4>>();
    std::cout << std::endl << std::endl;

    runbench<std::float16_t>();
    runbench<float>();
    runbench<double>();
    runbench<long double>();
    runbench<std::float128_t>();

    std::cout << out << std::endl;

    return 0;
}