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
// lcp[i] = common prefix length of the suffixes at sa[i] and sa[i + 1] (Kasai)
vector<int> lcpArray(const string& s, const vector<int>& sa) {
    int n = s.size();
    vector<int> rank(n), lcp(n > 0 ? n - 1 : 0);
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    int h = 0;
    for (int i = 0; i < n; ++i) {
        if (rank[i] == n - 1) { h = 0; continue; }
        int j = sa[rank[i] + 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
        lcp[rank[i]] = h;
        if (h > 0) --h;                                          // the next suffix loses one character
    }
    return lcp;
}
// the k-th smallest distinct substring (k from 1), or "-" if there are fewer
string kthSubstring(const string& s, ll k) {
    auto sa = suffixArray(s);
    auto lcp = lcpArray(s, sa);
    int n = s.size();
    for (int i = 0; i < n; ++i) {
        int shared = i ? lcp[i - 1] : 0;
        ll fresh = n - sa[i] - shared;                           // new substrings this suffix brings
        if (k <= fresh) return s.substr(sa[i], shared + k);
        k -= fresh;
    }
    return "-";
}
// [endregion]
int main() {
    string s;
    ll k;
    cin >> s >> k;
    cout << kthSubstring(s, k) << "\n";
}
