#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto big = [&](int lo) { long long hi = 1; for (int k = rng() % 19; k > 0; k--) hi *= 10; return (long long)(rng() % hi) + lo; };
    int t = rng() % 5 + 1; cout << t << "\n";
    while (t--) { long long a = big(0), b = big(0), m = big(1); cout << a << " " << b << " " << m << "\n"; }
}
