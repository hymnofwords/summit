#include <bits/stdc++.h>
using namespace std;
// Coins 1, 3 and 4. For every amount up to 9: the cashier's coins against the fewest possible.
int main() {
    vector<int> c = {1, 3, 4};
    int limit = 9;
    vector<int> best(limit + 1, INT_MAX);
    best[0] = 0;
    for (int x = 1; x <= limit; ++x) for (int coin : c) if (coin <= x) best[x] = min(best[x], best[x - coin] + 1);
    cout << "| amount | cashier's coins | cashier's count | fewest possible | same? |\n|---:|---|---:|---:|---|\n";
    for (int x = 1; x <= limit; ++x) {
        int rest = x, cnt = 0;
        string used;
        for (int j = 2; j >= 0; --j) while (rest >= c[j]) { rest -= c[j]; ++cnt; used += (used.empty() ? "" : " + ") + to_string(c[j]); }
        cout << "| " << x << " | " << used << " | " << cnt << " | " << best[x] << " | " << (cnt == best[x] ? "yes" : "NO") << " |\n";
    }
}
