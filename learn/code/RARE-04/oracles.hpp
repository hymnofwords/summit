#pragma once
#include <array>
#include <numeric>
#include <vector>

struct Cable { int u, v, colour; };

// [region dsu]
struct Dsu {
    std::vector<int> p;
    explicit Dsu(int n) : p(n) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool join(int a, int b) {                     // false when a and b are already joined
        a = find(a);
        b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};
// [endregion]

// [region rules]
// Rule 1: the marked cables form a forest (no loop).
auto forest_rule(int sites, const std::vector<Cable>& cables) {
    return [sites, &cables](const std::vector<char>& in) {
        Dsu d(sites);
        for (std::size_t i = 0; i < cables.size(); ++i)
            if (in[i] && !d.join(cables[i].u, cables[i].v)) return false;
        return true;
    };
}

// Rule 2: at most cap[c] marked items of each colour c.
auto colour_rule(const std::vector<int>& colour, const std::vector<int>& cap) {
    return [&colour, &cap](const std::vector<char>& in) {
        std::vector<int> used(cap.size(), 0);
        for (std::size_t i = 0; i < colour.size(); ++i)
            if (in[i] && ++used[colour[i]] > cap[colour[i]]) return false;
        return true;
    };
}
// [endregion]

// [region xor]
// Rule: no non-empty group of the marked numbers has XOR 0.
auto xor_rule(const std::vector<unsigned>& value) {
    return [&value](const std::vector<char>& in) {
        std::array<unsigned, 32> basis{};
        for (std::size_t i = 0; i < value.size(); ++i) {
            if (!in[i]) continue;
            unsigned x = value[i];
            for (int b = 31; b >= 0 && x; --b) {
                if (!(x >> b & 1U)) continue;
                if (!basis[b]) { basis[b] = x; break; }
                x ^= basis[b];
            }
            if (!x) return false;                 // made from earlier ones
        }
        return true;
    };
}
// [endregion]
