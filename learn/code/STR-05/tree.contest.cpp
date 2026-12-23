#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// size of the suffix tree of s + '$', read off the suffix array and the LCP array
pair<ll, ll> suffixTreeSize(string s) {
    s += '$';                                                    // smaller than every letter
    int n = s.size();
    vector<int> sa(n);
    iota(sa.begin(), sa.end(), 0);
    sort(sa.begin(), sa.end(), [&](int a, int b) { return s.compare(a, string::npos, s, b, string::npos) < 0; });
    ll nodes = 1, letters = 0;                                   // the root
    vector<int> depth = {0};                                     // string depths on the path to the last leaf
    for (int r = 0; r < n; ++r) {
        int shared = 0;
        if (r)
            while (s[sa[r] + shared] == s[sa[r - 1] + shared]) ++shared;
        while (depth.back() > shared) depth.pop_back();          // leave finished branches
        if (depth.back() < shared) {                             // split an edge: a new branching node
            depth.push_back(shared);
            ++nodes;
        }
        int leaf = n - sa[r];
        letters += leaf - shared;                                // the new part of this suffix
        depth.push_back(leaf);
        ++nodes;
    }
    return {nodes, letters};
}
// [endregion]
int main() {
    string s;
    cin >> s;
    auto [nodes, letters] = suffixTreeSize(s);
    cout << nodes << " " << letters << "\n";
}
