#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Poly = vector<ll>;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    const int P = 998244353;
    auto V = [&] { return R(0, 3) == 0 ? R(0, 3) : R(0, P - 1); };
    int m = R(0, 3) ? R(1, 70) : R(1, 5);
    set<int> seen;
    while ((int)seen.size() < m) seen.insert(R(0, 1) ? R(0, P - 1) : R(0, 3 * m));
    cout << m << "\n";
    vector<int> xs(seen.begin(), seen.end());
    shuffle(xs.begin(), xs.end(), rng);
    for (int x : xs) cout << x << " ";
    cout << "\n";
    for (int i = 0; i < m; ++i) cout << V() << " ";
    cout << "\n";
}
