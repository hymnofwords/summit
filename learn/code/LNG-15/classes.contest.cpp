#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<tuple<int, int, int, string>> v;
    for (int i = 0; i < n; ++i) { string s; int g, p; cin >> s >> g >> p; v.push_back({g, -p, i, s}); }
    sort(v.begin(), v.end());
    for (auto& t : v) cout << get<3>(t) << "\n";
}
