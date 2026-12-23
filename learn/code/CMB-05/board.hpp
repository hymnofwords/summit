#pragma once
#include <vector>
#include "mod.hpp"

// Guest i may refuse chair i (self[i]) and chair i+1 (next[i]); next[n-1] is ignored.
// [region rook]
// r[j] = ways to pick j refused (guest, chair) pairs with no guest or chair repeated.
inline std::vector<long long> pick_refusals(int n, const std::vector<int>& self, const std::vector<int>& next) {
    std::vector<long long> idle(n + 1, 0), took(n + 1, 0);   // was the previous cell picked?
    idle[0] = 1;
    for (int cell = 0; cell < 2 * n - 1; ++cell) {             // (0,0), (0,1), (1,1), (1,2), ...
        bool refused = (cell % 2 == 0 ? self : next)[cell / 2] != 0;
        for (int j = n; j >= 0; --j) {
            long long pick = (refused && j > 0) ? idle[j - 1] : 0;   // only after an unpicked cell
            idle[j] = (idle[j] + took[j]) % MOD;
            took[j] = pick;
        }
    }
    for (int j = 0; j <= n; ++j) idle[j] = (idle[j] + took[j]) % MOD;
    return idle;
}
// [endregion]

// [region exactly]
// exact[k] = seatings in which exactly k guests sit on a refused chair.
inline std::vector<long long> seatings(int n, const std::vector<int>& self, const std::vector<int>& next) {
    std::vector<long long> r = pick_refusals(n, self, next), exact(n + 1, 0);
    Binom choose(n);
    for (int k = 0; k <= n; ++k)
        for (int j = k; j <= n; ++j) {
            long long term = r[j] * choose.f[n - j] % MOD * choose(j, k) % MOD;
            exact[k] = (exact[k] + ((j - k) % 2 ? MOD - term : term)) % MOD;
        }
    return exact;
}
// [endregion]
