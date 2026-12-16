#pragma once

#include "multifloat.hpp"

template <typename T, int size>
bool MultiFloat<T, size>::operator==(MultiFloat<T, 1> _y) {
    return _x[0] == _y[0]; 
}

template <typename T, int size>
bool MultiFloat<T, size>::operator==(MultiFloat<T, 2> _y) {
    return _x[0] == _y[0] && 
           _x[1] == _y[1];
}

template <typename T, int size>
bool MultiFloat<T, size>::operator==(MultiFloat<T, 3> _y) {
    return _x[0] == _y[0] &&
           _x[1] == _y[1] &&
           _x[2] == _y[2];
}

template <typename T, int size>
bool MultiFloat<T, size>::operator==(MultiFloat<T, 4> _y) {
    return _x[0] == _y[0] &&
           _x[1] == _y[1] &&
           _x[2] == _y[2] &&
           _x[3] == _y[3];
}