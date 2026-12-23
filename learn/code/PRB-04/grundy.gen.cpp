#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), k = R(1, 3);
    vector<pair<int, int>> e;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (R(0, 2) == 0) e.push_back({i, j});
    cout << n << " " << e.size() << " " << k << "\n";
    for (auto [a, b] : e) cout << a << " " << b << "\n";
    while (k--) cout << R(0, n - 1) << " ";
    cout << "\n";
}
