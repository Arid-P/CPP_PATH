// ops.cpp

#include "ops.hpp"

int clamp_val(int x, int lo, int hi) {
    if (x > hi) {
        return hi;
    } else if (x < lo) {
        return lo;
    }

    return x;
}

int sum_range(int lo, int hi) {
    // AP fo(rmula
    return ((hi + lo) * (hi - lo + 1)) / 2;
}