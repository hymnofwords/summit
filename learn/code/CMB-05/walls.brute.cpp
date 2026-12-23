#include <iostream>
#include <vector>
#include "mod.hpp"
int main() {
    int n, s, e, lo, hi;
    std::cin >> n >> s >> e >> lo >> hi;
    std::vector<long long> at(hi - lo + 1, 0);
    at[s - lo] = 1;
    for (int step = 0; step < n; ++step) {
        std::vector<long long> next(at.size(), 0);
        for (std::size_t h = 0; h < at.size(); ++h) {
            if (h > 0) next[h - 1] = (next[h - 1] + at[h]) % MOD;
            if (h + 1 < at.size()) next[h + 1] = (next[h + 1] + at[h]) % MOD;
        }
        at = next;
    }
    std::cout << at[e - lo] << '\n';
}
