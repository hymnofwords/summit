#pragma once
#include <vector>

// [region flip]
// Split people into two teams so that everyone has at least half of their friends on the other side.
// While somebody has more friends on their own side, move them. Each move raises the number of
// friendships that cross between the teams, so the loop ends.
inline std::vector<int> split_teams(const std::vector<std::vector<int>>& friends, long long& moves) {
    int n = static_cast<int>(friends.size());
    std::vector<int> team(n, 0);
    moves = 0;
    bool moved = true;
    while (moved) {
        moved = false;
        for (int v = 0; v < n; ++v) {
            int same = 0;
            for (int u : friends[v]) same += team[u] == team[v];
            if (2 * same > static_cast<int>(friends[v].size())) {
                team[v] ^= 1;
                ++moves;
                moved = true;
            }
        }
    }
    return team;
}
// [endregion]

// [region king]
// beats[u][v] is true when u beat v. The player with most wins reaches everyone in at most two steps.
inline int champion(const std::vector<std::vector<bool>>& beats) {
    int n = static_cast<int>(beats.size()), best = 0, most = -1;
    for (int v = 0; v < n; ++v) {
        int wins = 0;
        for (int u = 0; u < n; ++u) wins += beats[v][u];
        if (wins > most) most = wins, best = v;
    }
    return best;
}
// [endregion]
