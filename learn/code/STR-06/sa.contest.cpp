#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// suffix array by prefix doubling, neighbour overlaps by Kasai, range minimum by a sparse table
struct SuffixLcp {
    vector<int> sa, rk;
    vector<vector<int>> mn;                       // mn[j][i] = min overlap over neighbours i .. i + 2^j - 1
    explicit SuffixLcp(const string& s) {
        int n = s.size();
        sa.resize(n);
        rk.assign(s.begin(), s.end());
        iota(sa.begin(), sa.end(), 0);
        for (int len = 1;; len *= 2) {
            auto key = [&](int i) { return pair(rk[i], i + len < n ? rk[i + len] : -1); };
            sort(sa.begin(), sa.end(), [&](int a, int b) { return key(a) < key(b); });
            vector<int> nr(n, 0);
            for (int i = 1; i < n; ++i) nr[sa[i]] = nr[sa[i - 1]] + (key(sa[i - 1]) < key(sa[i]));
            rk = nr;
            if (rk[sa[n - 1]] == n - 1) break;
        }
        vector<int> lcp(n, 0);                    // lcp[r] = overlap of sa[r] and sa[r + 1]
        for (int i = 0, h = 0; i < n; ++i) {
            if (rk[i] == n - 1) { h = 0; continue; }
            int j = sa[rk[i] + 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) ++h;
            lcp[rk[i]] = h;
            if (h) --h;
        }
        mn.push_back(lcp);
        for (int j = 1; (1 << j) <= n; ++j) {
            mn.push_back(mn[j - 1]);
            for (int i = 0; i + (1 << j) <= n; ++i) mn[j][i] = min(mn[j - 1][i], mn[j - 1][i + (1 << (j - 1))]);
        }
    }
    int query(int i, int j) const {               // longest common prefix of suffixes i and j
        if (i == j) return sa.size() - i;
        int a = rk[i], b = rk[j];
        if (a > b) swap(a, b);
        int k = __lg(b - a);
        return min(mn[k][a], mn[k][b - (1 << k)]);
    }
};
// [endregion]
int main() {
    string s;
    int q;
    cin >> s >> q;
    SuffixLcp t(s);
    while (q--) {
        int i, j;
        cin >> i >> j;
        cout << t.query(i, j) << "\n";
    }
}
