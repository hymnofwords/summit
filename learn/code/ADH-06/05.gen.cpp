#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 7;
    vector<int> d(n, n == 1 ? 0 : 1);
    if (n > 2) for (int i = 0; i < n - 2; ++i) ++d[rng() % n];
    if (rng() % 3 == 0) { int v = rng() % n; d[v] = rng() % 4; }
    cout << n << '\n';
    for (int x : d) cout << x << ' ';
    cout << '\n';
}
