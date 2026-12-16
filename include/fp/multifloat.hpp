#pragma once

#include <tuple>

template <typename T, int size>
class MultiFloat {
    private:
        T _x[size];

    public:
        MultiFloat() {}
        template <typename... Args>
        MultiFloat(Args... args) : _x{args...} {}
        MultiFloat(std::array<T, size> arr) : _x{arr} {}
        T& operator[](size_t i) { return _x[i]; }

        MultiFloat<T, 1> operator+(MultiFloat<T, 1> y);
        MultiFloat<T, 2> operator+(MultiFloat<T, 2> y);
        MultiFloat<T, 3> operator+(MultiFloat<T, 3> y);
        MultiFloat<T, 4> operator+(MultiFloat<T, 4> y);

        MultiFloat<T, 1> operator*(MultiFloat<T, 1> y);
        MultiFloat<T, 2> operator*(MultiFloat<T, 2> y);
        MultiFloat<T, 3> operator*(MultiFloat<T, 3> y);
        MultiFloat<T, 4> operator*(MultiFloat<T, 4> y);

        bool operator==(MultiFloat<T, 1> y);
        bool operator==(MultiFloat<T, 2> y);
        bool operator==(MultiFloat<T, 3> y);
        bool operator==(MultiFloat<T, 4> y);
};
