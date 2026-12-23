// Brute force: count trees by plain recursion on (nonterminal, substring), no table.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
vector<array<int,3>> R;
vector<pair<int,char>> S;
long long go(int A, const string& w) {
    long long total = 0;
    if (w.size() == 1) {
        for (auto& [a, ch] : S) if (a == A && ch == w[0]) ++total;
        return total % MOD;
    }
    for (auto& r : R) {
        if (r[0] != A) continue;
        for (size_t cut = 1; cut < w.size(); ++cut)
            total = (total + go(r[1], w.substr(0, cut)) * go(r[2], w.substr(cut))) % MOD;
    }
    return total;
}
int main() {
    int m, b, t;
    cin >> m >> b;
    R.resize(b);
    for (auto& r : R) cin >> r[0] >> r[1] >> r[2];
    cin >> t;
    S.resize(t);
    for (auto& s : S) cin >> s.first >> s.second;
    string w;
    cin >> w;
    cout << go(0, w) << "\n";
}
