#include <bits/stdc++.h>
using namespace std;
// What the forced rest day costs: profit with the rest rule against free trading, on random price walks.
int main() {
    printf("| days | profit with a rest day after each sale | profit with no rest rule | share kept |\n|---:|---:|---:|---:|\n");
    for (int days : {100, 1000, 10000, 100000}) {
        mt19937_64 rng(days);
        vector<long long> price(days);
        long long cur = 1000000;
        for (auto& p : price) { cur = max(1LL, cur + (long long)(rng() % 2001) - 1000); p = cur; }
        const long long NEG = -(1LL << 60);
        long long holding = NEG, justSold = NEG, freeMoney = 0;
        for (long long p : price) {
            long long nh = max(holding, freeMoney - p), ns = holding == NEG ? NEG : holding + p, nf = max(freeMoney, justSold);
            holding = nh; justSold = ns; freeMoney = nf;
        }
        long long withRest = max(justSold, freeMoney), without = 0;
        for (int i = 1; i < days; ++i) without += max(0LL, price[i] - price[i - 1]);
        printf("| %d | %lld | %lld | %.1f%% |\n", days, withRest, without, 100.0 * withRest / without);
    }
}
