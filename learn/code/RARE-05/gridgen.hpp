// Random lattice drawings. connected = a random spanning tree goes in first.
#pragma once
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

inline void make_drawing(unsigned seed, bool connected) {
    std::mt19937 rng(seed);
    auto pick = [&](int k) { return int(rng() % unsigned(k)); };
    int W = 1 + pick(4), H = 1 + pick(4), n = (W + 1) * (H + 1);
    auto id = [&](int x, int y) { return y * (W + 1) + x; };
    std::vector<std::pair<int, int>> possible;
    for (int y = 0; y <= H; ++y)
        for (int x = 0; x <= W; ++x) {
            if (x < W) possible.push_back({id(x, y), id(x + 1, y)});
            if (y < H) possible.push_back({id(x, y), id(x, y + 1)});
            if (x < W && y < H) {
                if (pick(2)) possible.push_back({id(x, y), id(x + 1, y + 1)});
                else possible.push_back({id(x + 1, y), id(x, y + 1)});
            }
        }
    std::shuffle(possible.begin(), possible.end(), rng);
    std::vector<int> boss(n);
    std::iota(boss.begin(), boss.end(), 0);
    auto find = [&](int v) {
        while (boss[v] != v) v = boss[v] = boss[boss[v]];
        return v;
    };
    int keep = pick(101);
    std::vector<std::pair<int, int>> chosen;
    for (auto [u, v] : possible) {
        bool needed = connected && find(u) != find(v);
        if (needed || pick(100) < keep) {
            chosen.push_back({u, v});
            boss[find(u)] = find(v);
        }
    }
    std::cout << n << ' ' << chosen.size() << '\n';
    for (int y = 0; y <= H; ++y)
        for (int x = 0; x <= W; ++x) std::cout << x << ' ' << y << '\n';
    for (auto [u, v] : chosen) std::cout << u + 1 << ' ' << v + 1 << '\n';
}
