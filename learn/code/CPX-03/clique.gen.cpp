#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 12), p = R(0, 100);
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) if (R(1, 100) <= p) e.push_back({i, j});
    cout << n << " " << e.size() << "\n";
    for (auto& [a, b] : e) cout << a << " " << b << "\n";
}
