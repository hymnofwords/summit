// Input: k m, then a1..ak (all >= 1). Output: a1^(a2^(...^ak)) mod m.
#include <iostream>
#include <vector>
using namespace std;
// [region snippet]
// "capped remainder": small numbers stay exact, big ones keep the remainder plus one extra m as a flag.
long long cap(long long v, long long m) { return v < m ? v : v % m + m; }

long long phi(long long n) {
    long long result = n;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;
        while (n % p == 0) n /= p;
        result -= result / p;
    }
    if (n > 1) result -= result / n;
    return result;
}

long long cappedPower(long long a, long long e, long long m) {
    long long result = cap(1, m), base = cap(a, m);
    while (e > 0) {
        if (e & 1) result = cap(result * base, m);
        base = cap(base * base, m);
        e >>= 1;
    }
    return result;
}

// cap of the tower a[i]^(a[i+1]^...) modulo m.
long long tower(const vector<long long>& a, size_t i, long long m) {
    if (m == 1) return 1;                           // every positive value caps to 1
    if (i + 1 == a.size()) return cap(a[i], m);
    long long e = tower(a, i + 1, phi(m));          // exponent, exact or reduced modulo phi(m)
    return cappedPower(a[i], e, m);
}
// [endregion]
int main() {
    int k;
    long long m;
    cin >> k >> m;
    vector<long long> a(k);
    for (auto& v : a) cin >> v;
    cout << tower(a, 0, m) % m << "\n";
}
