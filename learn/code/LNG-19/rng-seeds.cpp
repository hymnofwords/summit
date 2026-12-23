#include <bits/stdc++.h>
using namespace std;
int main() {
    mt19937_64 a(12345), b(12345), c(54321);
    cout << "two generators with seed 12345 agree on the first 5 numbers: ";
    bool same = true;
    for (int i = 0; i < 5; ++i) same &= (a() == b());
    cout << (same ? "yes" : "no") << "\n";
    mt19937_64 d(12345);
    cout << "a generator with seed 54321 gives the same first number as seed 12345: " << (c() == d() ? "yes" : "no") << "\n";
    cout << "first three numbers of seed 12345: ";
    mt19937_64 e(12345);
    for (int i = 0; i < 3; ++i) cout << e() % 1000 << ' ';
    cout << "(each taken mod 1000)\n\n";
    cout << "RAND_MAX on this compiler: " << RAND_MAX << "\n";
    mt19937 g(7);
    const unsigned long long k = 3ULL << 30;
    int below = 0, n = 300000;
    for (int i = 0; i < n; ++i) if (g() % k < (1ULL << 30)) ++below;
    cout << "g() % (3 * 2^30), 32-bit generator, " << n << " draws, seed 7\n";
    cout << "  share of results below 2^30: " << fixed << setprecision(3) << (double)below / n << "  (a fair draw gives 0.333)\n";
    mt19937 h(7);
    uniform_int_distribution<unsigned> dist(0, (unsigned)k - 1);
    below = 0;
    for (int i = 0; i < n; ++i) if (dist(h) < (1u << 30)) ++below;
    cout << "  with uniform_int_distribution: " << (double)below / n << "\n";
}
