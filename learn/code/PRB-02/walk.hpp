#pragma once
#include <cmath>
#include <utility>
#include <vector>

// From each room you take one of its doors, all equally likely. Room n-1 is the exit.
// Returns the expected number of steps from room 0, or -1 if it is infinite.
// [region reach]
std::vector<bool> reachable_from_start(const std::vector<std::vector<int>>& out) {
    int n = static_cast<int>(out.size()), exit_room = n - 1;
    std::vector<bool> seen(n, false);
    std::vector<int> todo{0};
    seen[0] = true;
    while (!todo.empty()) {
        int s = todo.back();
        todo.pop_back();
        if (s == exit_room) continue;  // the walk stops here
        for (int t : out[s])
            if (!seen[t]) {
                seen[t] = true;
                todo.push_back(t);
            }
    }
    return seen;
}
// Can every room the walk may visit still reach the exit?
bool always_escapes(const std::vector<std::vector<int>>& out, const std::vector<bool>& seen) {
    int n = static_cast<int>(out.size());
    std::vector<bool> good(n, false);
    good[n - 1] = true;
    for (int round = 0; round < n; ++round)
        for (int s = 0; s < n; ++s)
            for (int t : out[s])
                if (good[t]) good[s] = true;
    for (int s = 0; s < n; ++s)
        if (seen[s] && !good[s]) return false;
    return true;
}
// [endregion]
// [region gauss]
double expected_steps(const std::vector<std::vector<int>>& out) {
    int n = static_cast<int>(out.size());
    if (n == 1) return 0;
    std::vector<bool> seen = reachable_from_start(out);
    if (!always_escapes(out, seen)) return -1;
    // One row per room: E[s] - sum over doors of E[t] / doors = 1
    std::vector<std::vector<double>> a(n, std::vector<double>(n + 1, 0));
    for (int s = 0; s < n; ++s) {
        a[s][s] = 1;
        if (s == n - 1 || !seen[s]) continue;  // E[s] = 0: exit, or never visited
        a[s][n] = 1;
        for (int t : out[s]) a[s][t] -= 1.0 / static_cast<double>(out[s].size());
    }
    for (int col = 0; col < n; ++col) {
        int pivot = col;
        for (int r = col + 1; r < n; ++r)
            if (std::fabs(a[r][col]) > std::fabs(a[pivot][col])) pivot = r;
        std::swap(a[col], a[pivot]);
        for (int r = 0; r < n; ++r) {
            if (r == col) continue;
            double factor = a[r][col] / a[col][col];
            for (int c = col; c <= n; ++c) a[r][c] -= factor * a[col][c];
        }
    }
    return a[0][n] / a[0][0];
}
// [endregion]
