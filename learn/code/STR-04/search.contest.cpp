#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// starting positions of all suffixes in sorted order, by doubling the sorted prefix length
vector<int> suffixArray(const string& s) {
    int n = s.size();
    vector<int> sa(n), rk(s.begin(), s.end()), tmp(n);
    iota(sa.begin(), sa.end(), 0);
    for (int k = 1;; k *= 2) {
        auto key = [&](int i) { return pair(rk[i], i + k < n ? rk[i + k] : -1); };
        sort(sa.begin(), sa.end(), [&](int a, int b) { return key(a) < key(b); });
        if (n) tmp[sa[0]] = 0;
        for (int i = 1; i < n; ++i) tmp[sa[i]] = tmp[sa[i - 1]] + (key(sa[i - 1]) < key(sa[i]));
        rk = tmp;
        if (n == 0 || rk[sa[n - 1]] == n - 1) break;             // all ranks different
    }
    return sa;
}
// number of positions where p occurs: the matching suffixes form one block of the suffix array
int occurrences(const string& s, const vector<int>& sa, const string& p) {
    auto lo = lower_bound(sa.begin(), sa.end(), p, [&](int i, const string& q) { return s.compare(i, q.size(), q) < 0; });
    auto hi = upper_bound(sa.begin(), sa.end(), p, [&](const string& q, int i) { return s.compare(i, q.size(), q) > 0; });
    return hi - lo;
}
// [endregion]
int main() {
    string s;
    int q;
    cin >> s >> q;
    auto sa = suffixArray(s);
    while (q--) {
        string p;
        cin >> p;
        cout << occurrences(s, sa, p) << "\n";
    }
}
