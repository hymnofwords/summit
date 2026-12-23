#pragma once
#include <algorithm>
#include <set>
#include <utility>
#include <vector>

// [region peel]
// Smallest d such that every non-empty group has a member with at most d friends inside the group.
// Repeatedly remove a person with the fewest remaining friends.
inline int degeneracy(const std::vector<std::vector<int>>& friends) {
    int n = static_cast<int>(friends.size());
    std::vector<int> degree(n);
    std::set<std::pair<int, int>> queue;  // (remaining friends, person)
    std::vector<bool> gone(n, false);
    for (int v = 0; v < n; ++v) {
        degree[v] = static_cast<int>(friends[v].size());
        queue.insert({degree[v], v});
    }
    int answer = 0;
    while (!queue.empty()) {
        auto [d, v] = *queue.begin();
        queue.erase(queue.begin());
        gone[v] = true;
        answer = std::max(answer, d);
        for (int u : friends[v]) {
            if (gone[u]) continue;
            queue.erase({degree[u], u});
            queue.insert({--degree[u], u});
        }
    }
    return answer;
}
// [endregion]
