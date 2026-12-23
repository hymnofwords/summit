#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// lexicographically smallest permutation of 1..n with exactly k inversions; empty if none exists
vector<int> withInversions(int n, ll k) {
    if (k < 0 || k > (ll)n * (n - 1) / 2) return {};          // the only obstruction
    int reversedTail = 0;
    while ((ll)reversedTail * (reversedTail - 1) / 2 < k) ++reversedTail;
    vector<int> p;
    int fixed = n - reversedTail;
    for (int v = 1; v <= fixed; ++v) p.push_back(v);
    if (reversedTail == 0) return p;
    int extra = k - (ll)(reversedTail - 1) * (reversedTail - 2) / 2;
    int first = fixed + 1 + extra;                            // jumps over 'extra' smaller values
    p.push_back(first);
    for (int v = n; v > fixed; --v)
        if (v != first) p.push_back(v);
    return p;
}
// [endregion]
int main() {
    int n;
    ll k;
    cin >> n >> k;
    auto p = withInversions(n, k);
    if (p.empty()) cout << -1;
    else for (int v : p) cout << v << " ";
    cout << "\n";
}
