// Drunk walk, teaching version: a walker stands on square s of a corridor 0..L. Each step goes right with probability a/b, else left.
// Squares 0 and L are walls: the walker stays there for ever. Input: L, T, a, b, s. Output: the probability (modulo 998244353,
// as a fraction turned into a number) that the walker is on square L after T steps.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 998244353;
long long power(long long x, long long e) {
    long long r = 1;
    for (x %= MOD; e; e >>= 1, x = x * x % MOD)
        if (e & 1) r = r * x % MOD;
    return r;
}
// [region solve]
// mass[x] = probability of standing on square x after the steps made so far. Every step moves mass one square left or right,
// except that mass on a wall stays on the wall.
long long reachProbability(int L, int T, long long a, long long b, int s) {
    long long right = a % MOD * power(b, MOD - 2) % MOD;   // a / b modulo the prime
    long long left = (1 - right + MOD) % MOD;
    vector<long long> mass(L + 1, 0);
    mass[s] = 1;
    for (int step = 0; step < T; ++step) {
        vector<long long> next(L + 1, 0);
        next[0] = mass[0];
        next[L] = mass[L];
        for (int x = 1; x < L; ++x) {
            next[x + 1] = (next[x + 1] + mass[x] * right) % MOD;
            next[x - 1] = (next[x - 1] + mass[x] * left) % MOD;
        }
        mass = next;
    }
    return mass[L];
}
// [endregion]

int main() {
    int L, T, s;
    long long a, b;
    cin >> L >> T >> a >> b >> s;
    cout << reachProbability(L, T, a, b, s) << "\n";
}
