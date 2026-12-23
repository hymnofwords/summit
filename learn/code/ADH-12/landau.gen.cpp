#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 6);
    cout << n << "\n";
    vector<int> w(n, 0);
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) ++w[R(0, 1) ? i : j];
    if (R(0, 1) && n > 1) {
        int a = R(0, n - 1), b = R(0, n - 1);
        if (w[a] > 0) --w[a], ++w[b];
    }
    for (int x : w) cout << x << " ";
    cout << "\n";
}
