// Bug demo for CMB-01.01: the contest loop without its break multiplies once too often. Build only.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// [region snippet]
// Codes of length lo..hi over A letters + D digits that start with a letter and contain a digit.
ll doorCodes(ll A, ll D, int lo, int hi) {
    ll total = 0, all = A, letters = A;         // all = A * (A+D)^(len-1), letters = A^len, for len = 1
    for (int len = 1; len <= hi; len++) {
        if (len >= lo) total += all - letters;
        all *= A + D;
        letters *= A;
    }
    return total;
}
// [endregion]

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t; cin >> t;
    while (t--) { ll a, d; int lo, hi; cin >> a >> d >> lo >> hi; cout << doorCodes(a, d, lo, hi) << '\n'; }
}
