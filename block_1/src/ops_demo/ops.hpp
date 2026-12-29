// ops.cpp
#ifndef OPS_H
#define OPS_H

constexpr int kScale{2};

int clamp_val(int x, int lo, int hi);
int sum_range(int lo, int hi);
int xyz() {
    int x = 2 + 2;
    return x;
}

#endif