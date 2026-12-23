#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
// [region distinct]
// number of different non-empty texts that can be made by deleting letters from s
ll distinctSubsequences(const string& s) {
    vector<ll> endsWith(256, 0);
    ll all = 1;                                       // all texts so far, the empty one included
    for (unsigned char c : s) {
        ll fresh = all;                               // append c to every text we have
        all = (all + fresh - endsWith[c] + MOD) % MOD;  // the ones that ended in c already existed
        endsWith[c] = fresh;
    }
    return (all - 1 + MOD) % MOD;
}
// [endregion]
// [region lis]
// (length, number) of the longest strictly increasing subsequences, counted by positions
pair<int, ll> countLongest(const vector<ll>& a) {
    vector<ll> v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    int m = (int)v.size();
    vector<pair<int, ll>> tree(m + 1, {0, 0});
    auto merge = [](pair<int, ll>& x, const pair<int, ll>& y) {
        if (y.first > x.first) x = y;
        else if (y.first == x.first) x.second = (x.second + y.second) % MOD;
    };
    pair<int, ll> best{0, 0};
    for (ll x : a) {
        int r = (int)(lower_bound(v.begin(), v.end(), x) - v.begin());   // values smaller than x: ranks 1..r
        pair<int, ll> here{0, 0};
        for (int i = r; i > 0; i -= i & -i) merge(here, tree[i]);
        if (here.first == 0) here.second = 1;         // nothing before: start a new chain
        ++here.first;
        for (int i = r + 1; i <= m; i += i & -i) merge(tree[i], here);
        merge(best, here);
    }
    return best;
}
// [endregion]
// [region hidden]
// in how many ways (by positions) is t a subsequence of s?
ll hiddenWays(const string& s, const string& t) {
    vector<ll> ways(t.size() + 1, 0);
    ways[0] = 1;                                      // the empty word can be cut out in one way
    for (char c : s)
        for (size_t j = t.size(); j >= 1; --j)        // downwards: each letter of s is used once
            if (t[j - 1] == c) ways[j] = (ways[j] + ways[j - 1]) % MOD;
    return ways[t.size()];
}
// [endregion]
// [region super]
// a shortest text that contains both s and t as subsequences
string shortestSuper(const string& s, const string& t) {
    int n = (int)s.size(), m = (int)t.size();
    vector<vector<int>> len(n + 1, vector<int>(m + 1));
    for (int i = n; i >= 0; --i)
        for (int j = m; j >= 0; --j) {
            if (i == n || j == m) len[i][j] = (n - i) + (m - j);
            else if (s[i] == t[j]) len[i][j] = 1 + len[i + 1][j + 1];
            else len[i][j] = 1 + min(len[i + 1][j], len[i][j + 1]);
        }
    string out;
    int i = 0, j = 0;
    while (i < n && j < m) {
        if (s[i] == t[j]) out += s[i], ++i, ++j;
        else if (len[i + 1][j] <= len[i][j + 1]) out += s[i++];
        else out += t[j++];
    }
    return out + s.substr(i) + t.substr(j);
}
// [endregion]
// [region lcis]
// longest strictly increasing sequence that is a subsequence of both lists
int commonIncreasing(const vector<ll>& a, const vector<ll>& b) {
    vector<int> best(b.size(), 0);                    // best[j]: longest one that ends with b[j]
    for (ll x : a) {
        int before = 0;                               // best over smaller b-values to the left
        for (size_t j = 0; j < b.size(); ++j) {
            if (b[j] == x) best[j] = max(best[j], before + 1);
            else if (b[j] < x) before = max(before, best[j]);
        }
    }
    return best.empty() ? 0 : *max_element(best.begin(), best.end());
}
// [endregion]
bool inside(const string& s, const string& big) {
    size_t i = 0;
    for (char c : big) if (i < s.size() && s[i] == c) ++i;
    return i == s.size();
}
int main() {
    string s, t;
    int n, m;
    cin >> s >> t >> n;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;
    cin >> m;
    vector<ll> b(m);
    for (ll& x : b) cin >> x;
    string big = shortestSuper(s, t);
    auto [length, ways] = countLongest(a);
    cout << distinctSubsequences(s) << "\n" << length << " " << ways << "\n";
    cout << (inside(s, big) && inside(t, big) ? (int)big.size() : -1) << "\n" << commonIncreasing(a, b) << " " << hiddenWays(s, t) << "\n";
}
