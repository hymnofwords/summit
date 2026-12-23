#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int m = R(1, 120), a = R(0, 120), b = R(0, 120);
    if (R(0, 1)) {
        long long v = 1 % m;
        for (int i = R(0, 20); i; --i) v = v * a % m;
        b = v;
    }
    cout << a << " " << b << " " << m << "\n";
}
