#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 6);
    vector<int> d(n, 1);
    for (int i = 0; i < n - 2; ++i) ++d[R(0, n - 1)];
    if (R(0, 2) == 0) d[R(0, n - 1)] = R(0, n);
    cout << n << "\n";
    for (int x : d) cout << x << " ";
    cout << "\n";
}
