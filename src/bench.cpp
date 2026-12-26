#include <iostream>
#include <vector>
#include <stdfloat>
#include <meta>

#include "all.hpp"

#define N 10011
#define RUNS 11

double in;
double out;

bench_clock bc;

template <typename T, size_t Align = 64>
struct AlignedAllocator {
    using value_type = T;
    template <typename U> struct rebind { using other = AlignedAllocator<U, Align>; };
    AlignedAllocator() = default;
    template <typename U> AlignedAllocator(const AlignedAllocator<U, Align>&) {}
    T* allocate(size_t n) {
        void* p = nullptr;
        if (posix_memalign(&p, Align, n * sizeof(T)) != 0) throw std::bad_alloc();
        return static_cast<T*>(p);
    }
    void deallocate(T* p, size_t) noexcept { free(p); }
};
template <typename T, typename U, size_t A>
bool operator==(const AlignedAllocator<T, A>&, const AlignedAllocator<U, A>&) { return true; }
template <typename T, typename U, size_t A>
bool operator!=(const AlignedAllocator<T, A>&, const AlignedAllocator<U, A>&) { return false; }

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
void seq_add() {
    T a = frand<T>();
    T b = frand<T>();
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
void seq_mul() {
    T a = frand<T>();
    T b = frand<T>();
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
void throughput_add() {
    T a = frand<T>();
    T b = frand<T>();
    T c = frand<T>();
    T d = frand<T>();
    T e = frand<T>();
    T f = frand<T>();
    T g = frand<T>();
    T h = frand<T>();
    std::vector<double> vals(RUNS);

    for (int i = 0; i < N; i++) a *= b;
    for (int i = 0; i < RUNS; i++) {
        auto t1 = bc.get_cycles();
        for (int j = 0; j < N; j++) {
            a += a; a += a; a += a; 
            b += b; b += b; b += b;
            c += c; c += c; c += c;
            d += d; d += d; d += d;
            e += e; e += e; e += e;
            f += f; f += f; f += f;
            g += g; g += g; g += g;
            h += h; h += h; h += h;
        }
        auto t2 = bc.get_cycles();
        
        vals[i] = (double) (t2 - t1) / (N * 24);
    }

    stats(vals);

    T o = a + b + c + d + e + f + g + h;
    if constexpr (std::is_floating_point_v<T>) out += o; else out += o[0];
}

template <typename T>
void throughput_mul() {
    T a = frand<T>();
    T b = frand<T>();
    T c = frand<T>();
    T d = frand<T>();
    T e = frand<T>();
    T f = frand<T>();
    T g = frand<T>();
    T h = frand<T>();
    std::vector<double> vals(RUNS);

    for (int i = 0; i < N; i++) a *= b;
    for (int i = 0; i < RUNS; i++) {
        auto t1 = bc.get_cycles();
        for (int j = 0; j < N; j++) {
            a *= a; a *= a; a *= a;
            b *= b; b *= b; b *= b;
            c *= c; c *= c; c *= c;
            d *= d; d *= d; d *= d;
            e *= e; e *= e; e *= e;
            f *= f; f *= f; f *= f;
            g *= g; g *= g; g *= g;
            h *= h; h *= h; h *= h;
        }
        auto t2 = bc.get_cycles();
        
        vals[i] = (double) (t2 - t1) / (N * 24);
    }

    stats(vals);

    T o = a + b + c + d + e + f + g + h;
    if constexpr (std::is_floating_point_v<T>) out += o; else out += o[0];
}

template <typename T>
void simd() {
    // int n = 256;
    int n = 1024;
    int reps = 2000;

    // std::vector<T> a(n);
    std::vector<T, AlignedAllocator<T, 256>> x(n);
    std::vector<T, AlignedAllocator<T, 256>> y(n);
    std::vector<T, AlignedAllocator<T, 256>> z(n);

    for (int i = 0; i < n; i++) {
        // a[i] = frand<T>();
        x[i] = frand<T>();
        y[i] = frand<T>();
        z[i] = frand<T>();
    }

    std::vector<double> vals(RUNS);

    for (int i = 0; i < RUNS; i++) {
        auto t1 = bc.get_cycles();
            for (int k = 0; k < reps; k++) {
                for (int j = 0; j < n; j++) 
                    z[j] = x[j] + y[j];
                __asm__ __volatile__("" ::: "memory"); // banger ??
            }
        auto t2 = bc.get_cycles();
        
        vals[i] = (double) (t2 - t1) / (reps * n * 1);
        // std::cout << vals[i] << std::endl;
    }

    stats(vals);

    if constexpr (std::is_floating_point_v<T>) out += z[0]; else out += z[0][0];
}

template <typename T>
void runbench() {
    std::cout << "SEQ_ADD" << " FP" << bitsize<T>() << "   "; seq_add<T>();
    std::cout << "SEQ_ADD" << " FP" << bitsize<T>() << "x1 "; seq_add<multifloat<T, 1>>();
    std::cout << "SEQ_ADD" << " FP" << bitsize<T>() << "x2 "; seq_add<multifloat<T, 2>>();
    std::cout << "SEQ_ADD" << " FP" << bitsize<T>() << "x3 "; seq_add<multifloat<T, 3>>();
    std::cout << "SEQ_ADD" << " FP" << bitsize<T>() << "x4 "; seq_add<multifloat<T, 4>>();
    std::cout << "SEQ_MUL" << " FP" << bitsize<T>() << "   "; seq_mul<T>();
    std::cout << "SEQ_MUL" << " FP" << bitsize<T>() << "x1 "; seq_mul<multifloat<T, 1>>();
    std::cout << "SEQ_MUL" << " FP" << bitsize<T>() << "x2 "; seq_mul<multifloat<T, 2>>();
    std::cout << "SEQ_MUL" << " FP" << bitsize<T>() << "x3 "; seq_mul<multifloat<T, 3>>();
    std::cout << "SEQ_MUL" << " FP" << bitsize<T>() << "x4 "; seq_mul<multifloat<T, 4>>();
    std::cout << std::endl;
    std::cout << "THROUGHPUT_ADD" << " FP" << bitsize<T>() << "   "; throughput_add<T>();
    std::cout << "THROUGHPUT_ADD" << " FP" << bitsize<T>() << "x1 "; throughput_add<multifloat<T, 1>>();
    std::cout << "THROUGHPUT_ADD" << " FP" << bitsize<T>() << "x2 "; throughput_add<multifloat<T, 2>>();
    std::cout << "THROUGHPUT_ADD" << " FP" << bitsize<T>() << "x3 "; throughput_add<multifloat<T, 3>>();
    std::cout << "THROUGHPUT_ADD" << " FP" << bitsize<T>() << "x4 "; throughput_add<multifloat<T, 4>>();
    std::cout << "THROUGHPUT_MUL" << " FP" << bitsize<T>() << "   "; throughput_mul<T>();
    std::cout << "THROUGHPUT_MUL" << " FP" << bitsize<T>() << "x1 "; throughput_mul<multifloat<T, 1>>();
    std::cout << "THROUGHPUT_MUL" << " FP" << bitsize<T>() << "x2 "; throughput_mul<multifloat<T, 2>>();
    std::cout << "THROUGHPUT_MUL" << " FP" << bitsize<T>() << "x3 "; throughput_mul<multifloat<T, 3>>();
    std::cout << "THROUGHPUT_MUL" << " FP" << bitsize<T>() << "x4 "; throughput_mul<multifloat<T, 4>>();
    std::cout << std::endl;
    std::cout << "AXPY" << " FP" << bitsize<T>() << "   "; simd<T>();
    std::cout << "AXPY" << " FP" << bitsize<T>() << "x1 "; simd<multifloat<T, 1>>();
    std::cout << "AXPY" << " FP" << bitsize<T>() << "x2 "; simd<multifloat<T, 2>>();
    std::cout << "AXPY" << " FP" << bitsize<T>() << "x3 "; simd<multifloat<T, 3>>();
    std::cout << "AXPY" << " FP" << bitsize<T>() << "x4 "; simd<multifloat<T, 4>>();
    std::cout << std::endl;
    std::cout << std::endl;
}

void mpfrbench() {
    std::cout << "SEQ_ADD" << " MPFR" << 16  << " "; seq_add<mpfr_wrapper<16>>();
    std::cout << "SEQ_ADD" << " MPFR" << 32  << " "; seq_add<mpfr_wrapper<32>>();
    std::cout << "SEQ_ADD" << " MPFR" << 64  << " "; seq_add<mpfr_wrapper<64>>();
    std::cout << "SEQ_ADD" << " MPFR" << 128 << " "; seq_add<mpfr_wrapper<128>>();
    std::cout << "SEQ_ADD" << " MPFR" << 256 << " "; seq_add<mpfr_wrapper<256>>();
    std::cout << "SEQ_ADD" << " MPFR" << 512 << " "; seq_add<mpfr_wrapper<512>>();
    std::cout << "SEQ_MUL" << " MPFR" << 16  << " "; seq_mul<mpfr_wrapper<16>>();
    std::cout << "SEQ_MUL" << " MPFR" << 32  << " "; seq_mul<mpfr_wrapper<32>>();
    std::cout << "SEQ_MUL" << " MPFR" << 64  << " "; seq_mul<mpfr_wrapper<64>>();
    std::cout << "SEQ_MUL" << " MPFR" << 128 << " "; seq_mul<mpfr_wrapper<128>>();
    std::cout << "SEQ_MUL" << " MPFR" << 256 << " "; seq_mul<mpfr_wrapper<256>>();
    std::cout << "SEQ_MUL" << " MPFR" << 512 << " "; seq_mul<mpfr_wrapper<512>>();
    std::cout << std::endl;
    std::cout << "THROUGHPUT_ADD" << " MPFR" << 16  << " "; seq_add<mpfr_wrapper<16>>();
    std::cout << "THROUGHPUT_ADD" << " MPFR" << 32  << " "; seq_add<mpfr_wrapper<32>>();
    std::cout << "THROUGHPUT_ADD" << " MPFR" << 64  << " "; seq_add<mpfr_wrapper<64>>();
    std::cout << "THROUGHPUT_ADD" << " MPFR" << 128 << " "; seq_add<mpfr_wrapper<128>>();
    std::cout << "THROUGHPUT_ADD" << " MPFR" << 256 << " "; seq_add<mpfr_wrapper<256>>();
    std::cout << "THROUGHPUT_ADD" << " MPFR" << 512 << " "; seq_add<mpfr_wrapper<512>>();
    std::cout << "THROUGHPUT_MUL" << " MPFR" << 16  << " "; seq_mul<mpfr_wrapper<16>>();
    std::cout << "THROUGHPUT_MUL" << " MPFR" << 32  << " "; seq_mul<mpfr_wrapper<32>>();
    std::cout << "THROUGHPUT_MUL" << " MPFR" << 64  << " "; seq_mul<mpfr_wrapper<64>>();
    std::cout << "THROUGHPUT_MUL" << " MPFR" << 128 << " "; seq_mul<mpfr_wrapper<128>>();
    std::cout << "THROUGHPUT_MUL" << " MPFR" << 256 << " "; seq_mul<mpfr_wrapper<256>>();
    std::cout << "THROUGHPUT_MUL" << " MPFR" << 512 << " "; seq_mul<mpfr_wrapper<512>>();
    std::cout << std::endl;
    std::cout << "AXPY" << " MPFR" << 16  << " "; simd<mpfr_wrapper<16>>();
    std::cout << "AXPY" << " MPFR" << 32  << " "; simd<mpfr_wrapper<32>>();
    std::cout << "AXPY" << " MPFR" << 64  << " "; simd<mpfr_wrapper<64>>();
    std::cout << "AXPY" << " MPFR" << 128 << " "; simd<mpfr_wrapper<128>>();
    std::cout << "AXPY" << " MPFR" << 256 << " "; simd<mpfr_wrapper<256>>();
    std::cout << "AXPY" << " MPFR" << 512 << " "; simd<mpfr_wrapper<512>>();
}

int main(int argc, char* argv[]) {

    in = std::stod(argv[1]);

    std::cout << "WARMUP" << std::endl;
    seq_mul<multifloat<double, 4>>();
    seq_mul<multifloat<double, 4>>();
    seq_mul<multifloat<double, 4>>();
    seq_mul<multifloat<double, 4>>();
    std::cout << std::endl << std::endl;

    // runbench<std::float16_t>();
    runbench<float>();
    runbench<double>();
    // runbench<long double>();
    // runbench<std::float128_t>();

    mpfrbench();

    std::cout << out << std::endl;

    return 0;
}