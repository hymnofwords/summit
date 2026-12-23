#pragma once
#include "series.hpp"

// [region berlekamp-massey]
// Shortest c with s[i] = c[0]*s[i-1] + ... + c[L-1]*s[i-L] for every i >= L.
inline Poly berlekamp_massey(const Poly& s) {
    Poly now{1}, old{1};               // connection polynomials: sum now[j]*s[i-j] should be 0
    int length = 0, gap = 1, old_miss = 1;
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        int miss = s[i];
        for (int j = 1; j <= length; ++j) miss = add(miss, mul(now[j], s[i - j]));
        if (miss == 0) { ++gap; continue; }           // the rule survived this term
        Poly saved = now;
        int factor = mul(miss, inverse(old_miss));
        if (now.size() < old.size() + gap) now.resize(old.size() + gap, 0);
        for (std::size_t j = 0; j < old.size(); ++j)  // cancel the miss with the older failure
            now[j + gap] = sub(now[j + gap], mul(factor, old[j]));
        if (2 * length <= i) {                        // the rule must grow
            length = i + 1 - length;
            old = saved;
            old_miss = miss;
            gap = 1;
        } else ++gap;
    }
    now.resize(length + 1, 0);
    Poly c(length);
    for (int j = 0; j < length; ++j) c[j] = sub(0, now[j + 1]);
    return c;
}
// [endregion]
