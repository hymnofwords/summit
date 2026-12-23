#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), p = R(0, 100);
    vector<pair<int, int>> e;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (R(0, 99) < p) e.push_back({i, j});
    cout << n << " " << e.size() << "\n";
    for (auto [a, b] : e) cout << a << " " << b << "\n";
}
