#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 6), q = R(1, 30);
    cout << n << " " << q << "\n";
    while (q--) {
        int t = R(1, 3);
        if (t == 3) cout << "3\n";
        else cout << t << " " << R(1, n) << " " << R(1, n) << "\n";
    }
}
