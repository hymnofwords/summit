#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<pair<long long, long long>> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    ranges::sort(p);
    long long s = p.front().first + p.back().first, t = p.front().second + p.back().second;
    for (int i = 0; i < n; ++i)                     // sorted order reverses under the turn
        if (p[i].first + p[n - 1 - i].first != s || p[i].second + p[n - 1 - i].second != t) {
            puts("NO");
            return 0;
        }
    cout << "YES " << s << ' ' << t << '\n';
}
