// Look for a counterexample to "for all n in 1..N, claim(n)". One counterexample kills the claim;
// finding none proves nothing beyond the range that was tried.
#include <bits/stdc++.h>
using namespace std;

bool isPrime(long long v) {
    if (v < 2) return false;
    for (long long d = 2; d * d <= v; ++d)
        if (v % d == 0) return false;
    return true;
}

// [region hunt]
// Returns the smallest n in 1..limit for which claim(n) is false, or 0 if there is none.
long long firstCounterexample(const function<bool(long long)>& claim, long long limit) {
    for (long long n = 1; n <= limit; ++n)
        if (!claim(n)) return n;
    return 0;
}
// [endregion]

int main() {
    struct Row { const char* text; function<bool(long long)> claim; long long limit; };
    vector<Row> rows = {
        {"n*n + n + 41 is prime", [](long long n) { return isPrime(n * n + n + 41); }, 100},
        {"n*n + n is even", [](long long n) { return (n * n + n) % 2 == 0; }, 100000},
        {"n*n > n", [](long long n) { return n * n > n; }, 100000},
        {"n is prime implies n is odd", [](long long n) { return !isPrime(n) || n % 2 == 1; }, 100000},
        {"2^n > n*n", [](long long n) { return (1LL << n) > n * n; }, 40},
        {"n*n - n + 11 is prime", [](long long n) { return isPrime(n * n - n + 11); }, 100},
    };
    cout << "| claim | tried n = 1 to | smallest counterexample |\n|---|---:|---|\n";
    for (auto& r : rows) {
        long long c = firstCounterexample(r.claim, r.limit);
        cout << "| " << r.text << " | " << r.limit << " | ";
        if (c) cout << "n = " << c; else cout << "none found";
        cout << " |\n";
    }
}
