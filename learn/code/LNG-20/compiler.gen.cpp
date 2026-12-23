#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10);
    cout << n << "\n";
    for (int i = 0; i < n; ++i) cout << (((unsigned long long)rng() << 32 | rng()) >> R(0, 63)) << " ";
    cout << "\n";
}
