#pragma once
#include <vector>
#include "fn.hpp"

// [region chain]
// Booths in a row: replace one, or ask for one booth equal to booths l..r in order.
struct Chain {
    int size = 1;
    std::vector<Fn> t;

    explicit Chain(const std::vector<Fn>& v) {
        while (size < int(v.size())) size *= 2;
        t.assign(std::size_t(2 * size), Fn{});
        for (std::size_t i = 0; i < v.size(); ++i) t[std::size_t(size) + i] = v[i];
        for (int k = size - 1; k > 0; --k) t[k] = then(t[2 * k], t[2 * k + 1]);
    }

    void set(int i, const Fn& f) {
        int k = size + i;
        t[k] = f;
        for (k /= 2; k > 0; k /= 2) t[k] = then(t[2 * k], t[2 * k + 1]);
    }

    Fn get(int l, int r) const {                     // inclusive
        Fn left, right;
        for (int a = size + l, b = size + r + 1; a < b; a /= 2, b /= 2) {
            if (a & 1) left = then(left, t[a++]);    // grows to the right
            if (b & 1) right = then(t[--b], right);  // grows to the left
        }
        return then(left, right);
    }
};
// [endregion]
