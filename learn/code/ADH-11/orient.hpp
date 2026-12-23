#pragma once
#include <utility>
#include <vector>

// [region solve]
// Gives every road a direction so that each town has |out - in| as small as possible.
// Returns, for road i, the pair (from, to). Towns are numbered from 0.
inline std::vector<std::pair<int, int>> balance(int n, const std::vector<std::pair<int, int>>& roads) {
    int m = static_cast<int>(roads.size());
    std::vector<std::pair<int, int>> all = roads;
    std::vector<int> degree(n, 0);
    for (auto [a, b] : roads) ++degree[a], ++degree[b];
    for (int v = 0, waiting = -1; v < n; ++v) {                 // pair up the odd towns
        if (degree[v] % 2 == 0) continue;
        if (waiting < 0) waiting = v;
        else all.push_back({waiting, v}), waiting = -1;         // a temporary road
    }
    std::vector<std::vector<int>> at(n);
    for (int i = 0; i < static_cast<int>(all.size()); ++i) {
        at[all[i].first].push_back(i);
        at[all[i].second].push_back(i);
    }
    std::vector<int> next(n, 0);
    std::vector<bool> used(all.size(), false);
    std::vector<std::pair<int, int>> way(all.size());
    for (int start = 0; start < n; ++start) {
        int v = start;
        while (true) {
            while (next[v] < static_cast<int>(at[v].size()) && used[at[v][next[v]]]) ++next[v];
            if (next[v] == static_cast<int>(at[v].size())) {
                if (v == start) break;                          // nothing left to walk from here
                v = start;                                      // the walk closed; walk again
                continue;
            }
            int e = at[v][next[v]];
            used[e] = true;
            int w = all[e].first == v ? all[e].second : all[e].first;
            way[e] = {v, w};                                    // direct the road as we walk it
            v = w;
        }
    }
    way.resize(m);                                              // forget the temporary roads
    return way;
}
// [endregion]
