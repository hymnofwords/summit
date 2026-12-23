#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 7), m = R(1, 9), k = R(1, m);
    cout << n << " " << m << " " << k << "\n";
    for (int i = 0; i < m; ++i) cout << R(1, n) << " " << R(1, n) << "\n";
    vector<int> p(m);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    for (int i = 0; i < k; ++i) cout << p[i] << " ";
    cout << "\n";
}
