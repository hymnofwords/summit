// prizes: S k M. Choose k different integers from 1..M with sum S. Print the lexicographically smallest list
// (written in increasing order), or -1 if none exists.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll S, k, M;
    scanf("%lld %lld %lld", &S, &k, &M);
    ll lo = k * (k + 1) / 2;                                   // 1 + 2 + ... + k
    ll hi = (k <= M) ? k * M - k * (k - 1) / 2 : -1;           // M + (M-1) + ... + (M-k+1)
    if (k > M || S < lo || S > hi) { printf("-1\n"); return 0; }
    ll prev = 0, rem = S;
    for (ll i = 0; i < k; ++i) {
        ll r = k - i - 1;                                      // how many values come after this one
        ll topSum = r * M - r * (r - 1) / 2;                   // the most the later values can add up to
        ll x = max(prev + 1, rem - topSum);                    // smallest value that still lets the rest reach rem
        printf("%lld%c", x, i + 1 < k ? ' ' : '\n');
        rem -= x;
        prev = x;
    }
}
