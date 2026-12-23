// Input: a word of capital letters. Output: its distinct rearrangements, mod 1e9+7.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;
long long power(long long b, long long e) { long long r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
struct Choose {
    vector<long long> f, inv;
    Choose(int n) : f(n + 1, 1), inv(n + 1, 1) {
        for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % MOD;
        inv[n] = power(f[n], MOD - 2);
        for (int i = n; i > 0; --i) inv[i - 1] = inv[i] * i % MOD;
    }
    long long operator()(int n, int k) const { return k < 0 || k > n ? 0 : f[n] * inv[k] % MOD * inv[n - k] % MOD; }
};
// [region solve]
long long arrangements(const string& word) {
    array<int, 26> count{};
    for (char c : word) ++count[c - 'A'];
    Choose C(word.size());
    long long ways = 1;
    int left = word.size();                        // free places
    for (int letters : count) {
        ways = ways * C(left, letters) % MOD;      // choose places for this letter
        left -= letters;
    }
    return ways;
}
// [endregion]
int main() {
    string w;
    cin >> w;
    cout << arrangements(w) << "\n";
}
