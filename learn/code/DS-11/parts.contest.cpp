#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// which totals can be formed by choosing some of the parts (their sum is at most LIMIT)
const int LIMIT = 100000;
bitset<LIMIT + 1> reachableTotals(const vector<int>& parts) {
    map<int, int> howMany;
    for (int p : parts) howMany[p]++;                 // only O(sqrt(sum)) different sizes
    bitset<LIMIT + 1> can;
    can[0] = 1;
    for (auto [size, count] : howMany)
        for (int take = 1; count > 0; take *= 2) {    // bundles 1, 2, 4, ..., then the rest
            int bundle = min(take, count);
            count -= bundle;
            can |= can << (1LL * size * bundle);
        }
    return can;
}
// [endregion]
int main() {
    int k;
    cin >> k;
    vector<int> parts(k);
    int sum = 0;
    for (int& p : parts) cin >> p, sum += p;
    auto can = reachableTotals(parts);
    for (int s = 0; s <= sum; ++s)
        if (can[s]) cout << s << " ";
    cout << "\n";
}
