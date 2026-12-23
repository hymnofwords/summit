// Brute force: every set of ties, checked directly against the rules.
#include <bits/stdc++.h>
using namespace std;
string s;
int gap, n, best = 0;
vector<pair<int,int>> edges, chosen;
bool ok(char x, char y) { return (x=='A'&&y=='U')||(x=='U'&&y=='A')||(x=='C'&&y=='G')||(x=='G'&&y=='C'); }
void go(int e) {
    if (e == (int)edges.size()) { best = max(best, (int)chosen.size()); return; }
    go(e + 1);
    auto [i, j] = edges[e];
    for (auto [a, b] : chosen) {
        if (a == i || a == j || b == i || b == j) return;
        if ((a < i && i < b && b < j) || (i < a && a < j && j < b)) return;
    }
    chosen.push_back({i, j});
    go(e + 1);
    chosen.pop_back();
}
int main() {
    cin >> gap >> s;
    n = s.size();
    for (int i = 0; i < n; ++i) for (int j = i + gap + 1; j < n; ++j) if (ok(s[i], s[j])) edges.push_back({i, j});
    go(0);
    cout << best << "\n";
}
