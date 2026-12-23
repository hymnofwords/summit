#pragma once
#include <vector>
#include "oracles.hpp"

// [region fast]
// Largest forest using each colour at most once. Returns marks on the cables.
std::vector<char> colourful_forest(int sites, const std::vector<Cable>& cables, int colours) {
    int m = (int)cables.size();
    std::vector<char> in(m, 0);
    while (true) {
        std::vector<int> holder(colours, -1), from(m, -2), todo;
        for (int i = 0; i < m; ++i)
            if (in[i]) holder[cables[i].colour] = i;
        auto forest_without = [&](int drop) {
            Dsu d(sites);
            for (int i = 0; i < m; ++i)
                if (in[i] && i != drop) d.join(cables[i].u, cables[i].v);
            return d;
        };
        Dsu all = forest_without(-1);
        for (int x = 0; x < m; ++x)
            if (!in[x] && all.find(cables[x].u) != all.find(cables[x].v)) from[x] = -1, todo.push_back(x);
        int end = -1;
        for (std::size_t head = 0; head < todo.size() && end < 0; ++head) {
            int x = todo[head];                       // only outsiders are queued
            int y = holder[cables[x].colour];
            if (y < 0) { end = x; continue; }         // its colour is free
            if (from[y] != -2) continue;
            from[y] = x;                              // the only cable x can push out
            Dsu rest = forest_without(y);
            for (int z = 0; z < m; ++z)
                if (!in[z] && from[z] == -2 && rest.find(cables[z].u) != rest.find(cables[z].v))
                    from[z] = y, todo.push_back(z);
        }
        if (end < 0) return in;
        for (int v = end; v >= 0; v = from[v]) in[v] ^= 1;
    }
}
// [endregion]
