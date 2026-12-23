#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(2, 40), w = R(1, 100);
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << R(-w, w) << " " << R(-w, w) << "\n";
}
