#include <bits/stdc++.h>
using namespace std;
// [region snippet]
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; for (b %= MOD; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD; return r; }
// n x n grids with k colours, counted up to rotation by quarter turns
long long gridsUpToRotation(long long n, long long k) {
    long long cells = n * n;
    long long none = power(k, cells);                 // every grid survives no turn
    long long half = power(k, (cells + 1) / 2);       // half turn: cells pair up
    long long quarter = power(k, (cells + 3) / 4);    // quarter turn: cells in fours
    return (none + half + 2 * quarter) % MOD * power(4, MOD - 2) % MOD;
}
// [endregion]
int main() {
    long long n, k;
    cin >> n >> k;
    cout << gridsUpToRotation(n, k) << "\n";
}
