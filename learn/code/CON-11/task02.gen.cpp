#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 7), m = R(0, 12);
    cout << n << " " << m << "\n";
    for (int i = 0; i < m; ++i) cout << R(1, n) << " " << R(1, n) << "\n";
    vector<int> o(m);
    iota(o.begin(), o.end(), 1);
    shuffle(o.begin(), o.end(), rng);
    for (int x : o) cout << x << " ";
    cout << "\n";
}
