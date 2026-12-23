#pragma once
#include <vector>

// [region test]
// A move picks i and any amount d, and adds d to a[i] and to a[i + k], modulo m.
// Cells i, i+k, i+2k, ... form one chain. Each chain keeps its alternating sum.
inline bool can_trade(const std::vector<long long>& a, const std::vector<long long>& b, int k, long long m) {
    int n = static_cast<int>(a.size());
    for (int start = 0; start < k && start < n; ++start) {
        long long debt = 0;  // alternating sum of (b - a) along the chain, mod m
        long long sign = 1;
        for (int i = start; i < n; i += k) {
            debt = ((debt + sign * (b[i] - a[i])) % m + m) % m;
            sign = -sign;
        }
        if (debt != 0) return false;
    }
    return true;
}
// [endregion]

// [region moves]
struct Move {
    int at;
    long long amount;
};
// The moves themselves. Cell i is settled by the move at i, and is never touched again.
// Meaningful only when can_trade says yes.
inline std::vector<Move> trade_moves(std::vector<long long> a, const std::vector<long long>& b, int k, long long m) {
    std::vector<Move> moves;
    int n = static_cast<int>(a.size());
    for (int i = 0; i + k < n; ++i) {
        long long d = ((b[i] - a[i]) % m + m) % m;
        if (d == 0) continue;
        a[i] = (a[i] + d) % m;
        a[i + k] = (a[i + k] + d) % m;
        moves.push_back({i, d});
    }
    return moves;
}
// [endregion]
