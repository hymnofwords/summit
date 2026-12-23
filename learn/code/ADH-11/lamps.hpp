#pragma once
#include <optional>
#include <utility>
#include <vector>

// [region solve]
// Switch i flips both lamps in edges[i] (two different lamps, numbered from 0).
// Returns the switches to press once each so that every lamp ends dark, or nothing.
inline std::optional<std::vector<int>> darken(int n, const std::vector<std::pair<int, int>>& edges,
                                              std::vector<int> lit) {
    std::vector<std::vector<std::pair<int, int>>> wires(n);     // (other lamp, switch number)
    for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
        auto [a, b] = edges[i];
        wires[a].push_back({b, i});
        wires[b].push_back({a, i});
    }
    std::vector<int> parent(n, -1), up(n, -1), order, stack;    // up[v] = switch to the parent
    std::vector<bool> seen(n, false);
    for (int root = 0; root < n; ++root) {
        if (seen[root]) continue;
        stack.push_back(root);
        seen[root] = true;
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            order.push_back(v);                                 // parents come before children
            for (auto [w, id] : wires[v]) {
                if (seen[w]) continue;
                seen[w] = true;
                parent[w] = v;
                up[w] = id;
                stack.push_back(w);
            }
        }
    }
    std::vector<int> pressed;
    for (int i = n - 1; i >= 0; --i) {                          // children before parents
        int v = order[i];
        if (!lit[v]) continue;
        if (parent[v] < 0) return std::nullopt;                 // a lit root has no switch left
        pressed.push_back(up[v]);
        lit[v] = 0;
        lit[parent[v]] ^= 1;
    }
    return pressed;
}
// [endregion]
