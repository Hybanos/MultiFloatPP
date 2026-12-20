#pragma once

#include <tuple>

template <typename T, int N>
class multifloat {
    private:
        T _limbs[N];

    public:

        using limb_type = T;

        multifloat() {}
        template <typename... Args>
        multifloat(Args... args) : _limbs{args...} {}
        multifloat(std::array<T, N> arr) : _limbs{arr} {}
        T& operator[](size_t i) { return _limbs[i]; }

        constexpr multifloat<T, 1> operator+(multifloat<T, 1> y);
        constexpr multifloat<T, 2> operator+(multifloat<T, 2> y);
        constexpr multifloat<T, 3> operator+(multifloat<T, 3> y);
        constexpr multifloat<T, 4> operator+(multifloat<T, 4> y);

        constexpr void operator+=(multifloat<T, N> y) { *this = *this + y; }

        constexpr multifloat<T, N> operator-();
        constexpr multifloat<T, N> operator-(multifloat<T, N> y) { return *this + -y; }

        constexpr multifloat<T, 1> operator*(multifloat<T, 1> y);
        constexpr multifloat<T, 2> operator*(multifloat<T, 2> y);
        constexpr multifloat<T, 3> operator*(multifloat<T, 3> y);
        constexpr multifloat<T, 4> operator*(multifloat<T, 4> y);

        constexpr void operator*=(multifloat<T, N> y) { *this = *this * y; }

        constexpr bool operator==(multifloat<T, 1> y);
        constexpr bool operator==(multifloat<T, 2> y);
        constexpr bool operator==(multifloat<T, 3> y);
        constexpr bool operator==(multifloat<T, 4> y);

        constexpr bool isfinite();

        static constexpr int n_limbs() {
            if constexpr (std::is_floating_point_v<T>) {
                return N;
            } else {
                return N * T::n_limbs();
            }
        }
};
