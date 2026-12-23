#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int q = R(1, 8);
    cout << q << "\n";
    while (q--) cout << R(0, 50) << " " << R(1, 40) << " " << R(0, 90) << " " << R(0, 90) << "\n";
}
