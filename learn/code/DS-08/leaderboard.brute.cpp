// Reference for leaderboard.teach.cpp: count and sort the scores for every question.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n; vector<long long> s(n); for (auto& v : s) cin >> v;
    int q; cin >> q;
    while (q--) {
        string kind; long long x; cin >> kind >> x;
        if (kind == "set") { long long y; cin >> y; s[x] = y; }
        else if (kind == "above") { long long c = 0; for (auto v : s) c += v > x; cout << c << '\n'; }
        else { vector<long long> t = s; sort(t.rbegin(), t.rend()); cout << t[x - 1] << '\n'; }
    }
}
