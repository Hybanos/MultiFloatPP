#include <iostream>
#include <vector>
#include <stdfloat>

#include "all.hpp"

#define N 10011
#define RUNS 11

double in;
double out;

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

    for (int j = 0; j < RUNS; j++) {
        auto t1 = rdtsc();
        for (int i = 0; i < N; i++) {
            a += b; a += b; a += b;
            a += b; a += b; a += b;
            a += b; a += b; a += b;
        }
        auto t2 = rdtsc();
        
        vals[j] = (double) (t2 - t1) / (N * 9);
    }

    stats(vals);

    if constexpr (std::is_floating_point_v<T>) out += a; else out += a[0];
}

template <typename T>
void bench_mul() {
    T a = in;
    T b = in;
    std::vector<double> vals(RUNS);

    for (int j = 0; j < RUNS; j++) {
        auto t1 = rdtsc();
        for (int i = 0; i < N; i++) {
            a *= b; a *= b; a *= b;
            a *= b; a *= b; a *= b;
            a *= b; a *= b; a *= b;
        }
        auto t2 = rdtsc();
        
        vals[j] = (double) (t2 - t1) / (N * 9);
    }

    stats(vals);

    if constexpr (std::is_floating_point_v<T>) out += a; else out += a[0];
}

template <typename T>
void runbench() {
    std::cout << "ADD" << " FP" << sizeof(T) * 8 << "   "; bench_add<T>();
    std::cout << "ADD" << " FP" << sizeof(T) * 8 << "x1 "; bench_add<multifloat<T, 1>>();
    std::cout << "ADD" << " FP" << sizeof(T) * 8 << "x2 "; bench_add<multifloat<T, 2>>();
    std::cout << "ADD" << " FP" << sizeof(T) * 8 << "x3 "; bench_add<multifloat<T, 3>>();
    std::cout << "ADD" << " FP" << sizeof(T) * 8 << "x4 "; bench_add<multifloat<T, 4>>();
    std::cout << "MUL" << " FP" << sizeof(T) * 8 << "   "; bench_mul<T>();
    std::cout << "MUL" << " FP" << sizeof(T) * 8 << "x1 "; bench_mul<multifloat<T, 1>>();
    std::cout << "MUL" << " FP" << sizeof(T) * 8 << "x2 "; bench_mul<multifloat<T, 2>>();
    std::cout << "MUL" << " FP" << sizeof(T) * 8 << "x3 "; bench_mul<multifloat<T, 3>>();
    std::cout << "MUL" << " FP" << sizeof(T) * 8 << "x4 "; bench_mul<multifloat<T, 4>>();
    std::cout << std::endl;
}

int main(int argc, char* argv[]) {

    in = std::stod(argv[1]);

    std::cout << "WARMUP" << std::endl;
    bench_add<multifloat<double, 4>>();
    bench_add<multifloat<double, 4>>();
    bench_add<multifloat<double, 4>>();
    bench_add<multifloat<double, 4>>();
    std::cout << std::endl << std::endl;

    runbench<std::float16_t>();
    runbench<float>();
    runbench<double>();
    runbench<long double>();
    runbench<std::float128_t>();

    std::cout << out << std::endl;

    return 0;
}