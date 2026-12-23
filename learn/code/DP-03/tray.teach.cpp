// Tray game, teaching version. Cards lie in a row. Two players alternate. On a turn you take one card or two neighbouring cards,
// all from the left end or all from the right end (two cards need at least two on the tray). Each player maximises own total minus the other's.
// Output: first player's total minus second player's total.
// Input: n, then n card values.
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// [region solve]
long long tray(const vector<long long>& a) {
    int n = a.size();
    vector<vector<long long>> lead(n, vector<long long>(n, 0));
    // lead[l][r] = (best total for the player to move) - (the other's total), playing only on cards l..r.
    auto after = [&](int l, int r) -> long long {            // the value of what is left; an empty piece is worth 0
        return l > r ? 0 : lead[l][r];
    };
    for (int len = 1; len <= n; ++len) {
        for (int l = 0; l + len - 1 < n; ++l) {
            int r = l + len - 1;
            long long best = a[l] - after(l + 1, r);                  // one card from the left
            best = max(best, a[r] - after(l, r - 1));                  // one card from the right
            if (len >= 2) {
                best = max(best, a[l] + a[l + 1] - after(l + 2, r));   // two cards from the left
                best = max(best, a[r] + a[r - 1] - after(l, r - 2));   // two cards from the right
            }
            lead[l][r] = best;
        }
    }
    return lead[0][n - 1];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    cout << tray(a) << "\n";
}
