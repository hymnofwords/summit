#pragma once
#include "generic.hpp"

// Range add; ask for the sum of values and the sum of their squares.
// [region policy]
struct SquaresPolicy {
    struct S {
        long long sum = 0;
        long long squares = 0;
        long long len = 0;
    };
    using F = long long;  // "add f to everyone"
    static S leaf(long long x) { return {x, x * x, 1}; }
    static S op(S a, S b) { return {a.sum + b.sum, a.squares + b.squares, a.len + b.len}; }
    static S e() { return {}; }
    static S mapping(F f, S x) {
        // (v + f)^2 = v^2 + 2fv + f^2, summed over len values. Use the OLD sum.
        return {x.sum + f * x.len, x.squares + 2 * f * x.sum + f * f * x.len, x.len};
    }
    static F composition(F newer, F older) { return newer + older; }
    static F id() { return 0; }
};
// [endregion]
