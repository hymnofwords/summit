#pragma once
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

// [region order]
// Kahn's algorithm: every edge of the DAG goes from earlier to later in the result.
inline std::vector<int> topo_order(const std::vector<std::vector<int>>& adj) {
    std::vector<int> waiting(adj.size(), 0), order;
    for (const auto& out : adj)
        for (int w : out) ++waiting[w];
    for (int v = 0; v < static_cast<int>(adj.size()); ++v)
        if (waiting[v] == 0) order.push_back(v);
    for (std::size_t i = 0; i < order.size(); ++i)
        for (int w : adj[order[i]])
            if (--waiting[w] == 0) order.push_back(w);
    return order;
}
// [endregion]

// [region batches]
// Answers "can s reach t?" for many pairs, 64 pairs per sweep, with one word per vertex.
inline std::vector<char> reach_pairs(const std::vector<std::vector<int>>& adj,
                                     const std::vector<std::pair<int, int>>& asks) {
    std::vector<int> order = topo_order(adj);
    std::vector<char> answer(asks.size());
    std::vector<std::uint64_t> mask(adj.size());
    for (std::size_t base = 0; base < asks.size(); base += 64) {
        std::size_t size = std::min<std::size_t>(64, asks.size() - base);
        std::fill(mask.begin(), mask.end(), 0);
        for (std::size_t i = 0; i < size; ++i)
            mask[asks[base + i].first] |= std::uint64_t{1} << i;     // token i starts at its source
        for (int v : order)
            for (int w : adj[v]) mask[w] |= mask[v];                 // tokens travel along edges
        for (std::size_t i = 0; i < size; ++i)
            answer[base + i] = (mask[asks[base + i].second] >> i) & 1;
    }
    return answer;
}
// [endregion]
