#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7);
    vector<pair<int, int>> e;
    for (int v = 1; v < n; ++v) e.push_back({R(0, v - 1), v});
    for (int k = R(0, 4); k > 0 && n > 1; --k) e.push_back({R(0, n - 1), R(0, n - 1)});
    cout << n << " " << e.size() << "\n";
    for (auto [a, b] : e) cout << a << " " << b << "\n";
}
