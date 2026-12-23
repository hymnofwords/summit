// Peaceful groups, teaching version.
// Input: n and m (1 <= n <= 12), then m lines "u v" (1-based): pairs of people who cannot be in the same group.
// Output: the number of ways to split the n people into groups (unordered, no empty group) so that no group holds a quarrelling pair.
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

// valid[mask] is true when nobody in the mask quarrels with anybody else in it.
// dp[mask] = ways to split the people of mask into peaceful groups. To avoid counting the same split in several orders,
// the group that contains the LOWEST person of the mask is chosen first: it is some submask of mask that contains that person.
ll countSplits(int n, const std::vector<int>& quarrel) {              // quarrel[i] = mask of the people i quarrels with
    int full = (1 << n) - 1;
    std::vector<char> valid(1 << n, 1);
    for (int mask = 1; mask <= full; ++mask) {
        int low = mask & -mask, rest = mask ^ low, who = __builtin_ctz(mask);
        valid[mask] = valid[rest] && !(quarrel[who] & rest);
    }
    std::vector<ll> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 1; mask <= full; ++mask) {
        int low = mask & -mask;
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask)            // every non-empty submask of mask
            if ((sub & low) && valid[sub]) dp[mask] += dp[mask ^ sub];
    }
    return dp[full];
}
// [endregion]

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> quarrel(n, 0);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        --u; --v;
        quarrel[u] |= 1 << v;
        quarrel[v] |= 1 << u;
    }
    std::cout << countSplits(n, quarrel) << "\n";
}
