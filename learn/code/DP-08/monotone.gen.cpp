#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10), q = R(1, 10);
    cout << n << " " << q << "\n";
    vector<int> m(n), x(q);
    for (int& v : m) v = R(-6, 6);
    for (int& v : x) v = R(-15, 15);
    sort(m.rbegin(), m.rend());
    sort(x.begin(), x.end());
    for (int v : m) cout << v << " " << R(-20, 20) << "\n";
    for (int v : x) cout << v << "\n";
}
