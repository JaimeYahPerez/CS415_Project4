#pragma once

#include "knapsack.hpp"

inline bool higherPriority(const Item& a, const Item& b) {
    long long left = a.value * b.weight;
    long long right = b.value * a.weight;

    if (left != right)
        return left > right;

    return a.index < b.index;
}