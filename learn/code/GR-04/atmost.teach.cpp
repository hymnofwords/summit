// At most k roads, teaching version: Bellman-Ford rounds, where round j knows the best cost using at most j roads.
// Input: n m k, then m one-way roads a b c (c may be negative). Output: the least cost of a walk from 1 to n that uses
// at most k roads, or -1 if there is none.
#include <array>
#include <iostream>
#include <vector>
// [region solve]
long long cheapestWithAtMost(int n, const std::vector<std::array<int, 3>>& roads, int k) {
    const long long INF = 4e18;
    std::vector<long long> best(n + 1, INF);                       // best[v] = cheapest with at most `round` roads
    best[1] = 0;
    for (int round = 1; round <= k; ++round) {
        std::vector<long long> next = best;                        // keeping `best` means "at most", not "exactly"
        for (auto [a, b, c] : roads)
            if (best[a] < INF && best[a] + c < next[b]) next[b] = best[a] + c;
        if (next == best) break;                                   // nothing changed, so more rounds change nothing
        best = next;
    }
    return best[n] == INF ? -1 : best[n];
}
// [endregion]

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::array<int, 3>> roads(m);
    for (auto& r : roads) std::cin >> r[0] >> r[1] >> r[2];
    std::cout << cheapestWithAtMost(n, roads, k) << "\n";
}
