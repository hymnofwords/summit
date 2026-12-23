#pragma once
#include <algorithm>
#include <bit>
#include <vector>
#include "fn.hpp"

// The same question with about n log log n stored booths and at most two combinations.
struct SqrtTree {
    struct Layer {
        int bits, inner;                             // segments of 2^bits, cut into blocks of 2^inner
        std::vector<Fn> pref, suf, between;
    };
    std::vector<Fn> a;
    std::vector<Layer> layers;
    std::vector<int> layer_of;                       // highest differing bit -> layer

    explicit SqrtTree(std::vector<Fn> v) : a(std::move(v)) {
        const int top = std::max(1, int(std::bit_width(a.size() - 1)));
        a.resize(std::size_t(1) << top);             // pad with do-nothing booths
        layer_of.assign(std::size_t(top), -1);
        for (int bits = top; bits >= 2; bits = (bits + 1) / 2) build(bits, (bits + 1) / 2);
    }

    // [region build]
    void build(int bits, int inner) {
        const int n = int(a.size()), block = 1 << inner, count = 1 << (bits - inner);
        Layer y{bits, inner, a, a, std::vector<Fn>(std::size_t(n >> bits) * count * count)};
        for (int s = 0; s < n; s += block) {
            for (int i = s + 1; i < s + block; ++i) y.pref[i] = then(y.pref[i - 1], a[i]);
            for (int i = s + block - 2; i >= s; --i) y.suf[i] = then(a[i], y.suf[i + 1]);
        }
        for (int seg = 0; seg < (n >> bits); ++seg)
            for (int i = 0; i < count; ++i) {
                Fn run;
                for (int j = i; j < count; ++j) {    // blocks i..j of this segment
                    run = then(run, y.suf[std::size_t((seg << bits) + j * block)]);
                    y.between[std::size_t((seg * count + i) * count + j)] = run;
                }
            }
        for (int h = inner; h < bits; ++h) layer_of[std::size_t(h)] = int(layers.size());
        layers.push_back(std::move(y));
    }
    // [endregion]

    // [region get]
    Fn get(int l, int r) const {
        if (l == r) return a[std::size_t(l)];
        const int h = std::bit_width(unsigned(l ^ r)) - 1;
        if (h == 0) return then(a[l], a[r]);         // neighbours in one pair
        const Layer& y = layers[std::size_t(layer_of[std::size_t(h)])];
        const int count = 1 << (y.bits - y.inner), seg = l >> y.bits;
        const int bl = (l >> y.inner) & (count - 1), br = (r >> y.inner) & (count - 1);
        Fn result = y.suf[std::size_t(l)];
        if (bl + 1 <= br - 1) result = then(result, y.between[std::size_t((seg * count + bl + 1) * count + br - 1)]);
        return then(result, y.pref[std::size_t(r)]);
    }
    // [endregion]
};
