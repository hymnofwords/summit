#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    for (;;) {
        int a = R(0, 60), b = R(1, 60), c = R(1, 60), d = R(1, 60);
        if (a * d < c * b) { cout << a << " " << b << " " << c << " " << d << "\n"; break; }
    }
}
