#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
// Walk the bits of n from the top, keeping S = 1 + r + ... + r^(k-1) and P = r^k for the prefix k.
int main() {
    ll r, n, m;
    scanf("%lld %lld %lld", &r, &n, &m);
    r %= m;
    ull S = 0, P = 1 % m;
    for (int b = 62; b >= 0; --b) {
        S = (ull)((__int128)S * (1 + P) % m);          // k -> 2k
        P = (ull)((__int128)P * P % m);
        if (n >> b & 1) {                              // k -> k + 1
            S = (ull)((1 + (__int128)r * S) % m);
            P = (ull)((__int128)P * r % m);
        }
    }
    printf("%llu\n", S % m);
}
