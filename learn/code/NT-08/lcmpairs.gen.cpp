#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    unsigned long long n = 1, primes[] = {2, 2, 2, 3, 3, 5, 7, 11, 13, 101, 9973, 31607};
    for (int i = rng() % 8; i; --i) {
        auto p = primes[rng() % 12];
        if (n * p <= 1000000000ULL) n *= p;
    }
    if (rng() % 4 == 0) n = rng() % 1000000000 + 1;
    cout << n << "\n";
}
