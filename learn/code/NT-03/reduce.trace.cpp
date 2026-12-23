#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 U;
// Factorials, exact against reduced modulo 10^9+7: the exact value leaves 64 bits at 21!, the reduced value never leaves 10^9+7.
string str(U v) { string s; do { s += char('0' + (int)(v % 10)); v /= 10; } while (v); reverse(s.begin(), s.end()); return s; }
int main() {
    const long long MOD = 1000000007;
    printf("| n | n! (exact) | fits in 64 bits? | n! mod 10^9+7 |\n|---:|---:|:---:|---:|\n");
    U exact = 1;
    long long reduced = 1;
    for (int n = 1; n <= 25; ++n) {
        exact *= n;
        reduced = reduced * n % MOD;
        bool fits = exact <= (U)9223372036854775807ULL;
        if (n <= 5 || n >= 18) printf("| %d | %s | %s | %lld |\n", n, str(exact).c_str(), fits ? "yes" : "no", reduced);
        else if (n == 6) printf("| ... | ... | yes | ... |\n");
    }
}
