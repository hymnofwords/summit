#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const int LIMIT = 100000;
// which totals can be formed from a subset of the items? 64 totals are handled per machine word
bitset<LIMIT + 1> reachable(const vector<int>& items) {
    bitset<LIMIT + 1> can;
    can[0] = 1;
    for (int x : items)
        if (x <= LIMIT) can |= can << x;
    return can;
}
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> items(n);
    for (auto& x : items) cin >> x;
    auto can = reachable(items);
    while (q--) {
        int s;
        cin >> s;
        cout << (can[s] ? "YES" : "NO") << "\n";
    }
}
