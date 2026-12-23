// Largest group of mutual friends, teaching version.
// Input: n and m (1 <= n <= 36), then m lines "u v" (1-based): u and v are friends.
// Output: the size of the largest set of people who are all friends with each other.
#include <iostream>
#include <vector>

// [region solve]
typedef unsigned long long ull;

std::vector<ull> friends;      // friends[v] = mask of the people v knows
int best = 0;

// "group" holds the people chosen so far (only its size matters here), "candidates" the people who could still join:
// each of them knows everybody chosen and comes later in the numbering than everybody chosen.
void grow(ull candidates, int groupSize) {
    if (groupSize > best) best = groupSize;
    while (candidates) {
        // Bound: even if every remaining candidate joined, the group could not beat the best so far.
        if (groupSize + __builtin_popcountll(candidates) <= best) return;
        int v = __builtin_ctzll(candidates);
        candidates &= candidates - 1;                      // v is tried now, and never again by this call
        grow(candidates & friends[v], groupSize + 1);      // keep only the candidates who also know v
    }
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    friends.assign(n, 0);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        --u; --v;
        friends[u] |= 1ULL << v;
        friends[v] |= 1ULL << u;
    }
    grow(n == 64 ? ~0ULL : (1ULL << n) - 1, 0);
    std::cout << best << "\n";
}
