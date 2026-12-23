#pragma once
#include <utility>
#include <vector>

// [region solve]
using Round = std::vector<std::pair<int, int>>;                 // swaps that share no position

// The box in place i belongs in place goal[i] (places from 0). Returns 0, 1 or 2 rounds.
inline std::vector<Round> twoRounds(const std::vector<int>& goal) {
    int n = static_cast<int>(goal.size());
    Round first, second;
    std::vector<bool> seen(n, false);
    bool longCycle = false;
    for (int s = 0; s < n; ++s) {
        if (seen[s]) continue;
        std::vector<int> c;                                     // box in c[j] belongs in c[j+1]
        for (int v = s; !seen[v]; v = goal[v]) seen[v] = true, c.push_back(v);
        int len = static_cast<int>(c.size());
        if (len > 2) longCycle = true;
        for (int j = 0; j < len; ++j) {
            int k = (len - j) % len;                            // round 1: index j <-> -j
            if (j < k) first.push_back({c[j], c[k]});
            int t = (len + 1 - j) % len;                        // round 2: index j <-> 1 - j
            if (j < t) second.push_back({c[j], c[t]});
        }
    }
    std::vector<Round> answer;
    if (!longCycle) {                                           // round 1 is empty here
        if (!second.empty()) answer.push_back(second);
    } else {
        answer.push_back(first);
        answer.push_back(second);
    }
    return answer;
}
// [endregion]
