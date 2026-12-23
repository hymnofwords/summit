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
// [endregion]
int main() {
    string s;
    cin >> s;
    for (int i : suffixArray(s)) cout << i << " ";
    cout << "\n";
}
