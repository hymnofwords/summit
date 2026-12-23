#pragma once
#include <set>
#include <vector>

using Perm = std::vector<int>;

// [region cycles]
// The lengths of the loops that the move p makes on the positions.
inline std::vector<int> loop_lengths(const Perm& p) {
    std::vector<int> lengths;
    std::vector<bool> seen(p.size(), false);
    for (int start = 0; start < static_cast<int>(p.size()); ++start) {
        int length = 0;
        for (int i = start; !seen[i]; i = p[i]) {
            seen[i] = true;
            ++length;
        }
        if (length > 0) lengths.push_back(length);
    }
    return lengths;
}
// [endregion]

// [region group]
// Every move you can make by repeating the given moves in any order.
inline std::vector<Perm> closure(const std::vector<Perm>& moves, int n) {
    Perm identity(n);
    for (int i = 0; i < n; ++i) identity[i] = i;
    std::set<Perm> seen{identity};
    std::vector<Perm> group{identity};
    for (std::size_t head = 0; head < group.size(); ++head)
        for (const Perm& m : moves) {
            Perm next(n);
            for (int i = 0; i < n; ++i) next[i] = m[group[head][i]];
            if (seen.insert(next).second) group.push_back(next);
        }
    return group;
}
// [endregion]

// [region inventory]
// result[r] = number of different black/white colourings with exactly r black places.
inline std::vector<long long> inventory(const std::vector<Perm>& group, int n) {
    std::vector<long long> total(n + 1, 0);
    for (const Perm& g : group) {
        std::vector<long long> poly(n + 1, 0);
        poly[0] = 1;
        for (int len : loop_lengths(g))              // multiply by (1 + x^len)
            for (int r = n; r >= len; --r) poly[r] += poly[r - len];
        for (int r = 0; r <= n; ++r) total[r] += poly[r];
    }
    for (long long& t : total) t /= static_cast<long long>(group.size());
    return total;
}
// [endregion]

inline std::vector<Perm> turns_and_flips(int n, bool flips) {
    Perm turn(n), flip(n);
    for (int i = 0; i < n; ++i) {
        turn[i] = (i + 1) % n;
        flip[i] = n - 1 - i;
    }
    return closure(flips ? std::vector<Perm>{turn, flip} : std::vector<Perm>{turn}, n);
}

// Faces of a cube: 0 top, 1 bottom, 2 front, 3 back, 4 left, 5 right.
inline std::vector<Perm> cube_rotations() {
    Perm spin{0, 1, 5, 4, 2, 3};   // about the vertical axis
    Perm roll{2, 3, 1, 0, 4, 5};   // about the left-right axis
    return closure({spin, roll}, 6);
}

// [region cube]
inline long long colour_count(const std::vector<Perm>& group, long long k) {
    long long total = 0;
    for (const Perm& g : group) {
        long long fixed = 1;
        for (std::size_t c = 0; c < loop_lengths(g).size(); ++c) fixed *= k;
        total += fixed;
    }
    return total / static_cast<long long>(group.size());
}
// [endregion]
