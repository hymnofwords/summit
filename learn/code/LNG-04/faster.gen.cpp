#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int t = rng() % 6 + 1; cout << t << "\n";
    while (t--) {
        long long a = rng() % 1000 + 1, b = rng() % 1000 + 1, k = rng() % 1000 + 1;
        int kind = rng() % 3;
        if (kind == 0) cout << a << " " << b << " " << a * k << " " << b * k << "\n";
        else if (kind == 1) { long long n = 1'000'000'000 - rng() % 1000; cout << n - 1 << " " << n << " " << n - 2 << " " << n - 1 << "\n"; }
        else cout << a << " " << b << " " << rng() % 1000 + 1 << " " << rng() % 1000 + 1 << "\n";
    }
}
