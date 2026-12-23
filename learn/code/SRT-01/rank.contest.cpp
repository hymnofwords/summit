#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; scanf("%d", &n);
    vector<pair<int, int>> v(n);
    for (auto& p : v) scanf("%d %d", &p.first, &p.second);
    stable_sort(v.begin(), v.end(), [](const pair<int, int>& a, const pair<int, int>& b) { return a.first < b.first; });
    for (int i = 0; i < n; ++i) printf("%d%c", v[i].second, i + 1 < n ? ' ' : '\n');
}
