#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8), m = n > 1 ? R(0, 14) : 0;
    cout << n << " " << m << "\n";
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    for (int i = 0; i < m; ++i) { int a = R(0, n - 2), b = R(a + 1, n - 1); cout << p[a] << " " << p[b] << "\n"; }
}
