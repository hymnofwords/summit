#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 8), q = R(1, 25), versions = 1;
    cout << n << " " << q << "\n";
    while (q--) {
        if (R(0, 1)) cout << "1 " << R(0, versions - 1) << " " << R(1, n) << " " << R(-9, 9) << "\n", ++versions;
        else { int a = R(1, n), b = R(1, n); if (a > b) swap(a, b); cout << "2 " << R(0, versions - 1) << " " << a << " " << b << "\n"; }
    }
}
