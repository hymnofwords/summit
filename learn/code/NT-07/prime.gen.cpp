#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937_64 rng(atoi(argv[1]));
    int q = rng() % 6 + 1;
    cout << q << "\n";
    while (q--) {
        u64 kind = rng() % 4;
        u64 n = kind == 0 ? rng() % 100 : kind == 1 ? rng() % 1000000 : kind == 2 ? rng() % 1000000000000ULL : (rng() % 100000 + 2) * (rng() % 100000 + 2);
        cout << n << "\n";
    }
}
