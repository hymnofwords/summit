// NT-01.06: counting divisors without listing them.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region factorise]
// Prime factorisation by trial division: pairs (prime, exponent), smallest prime first.
vector<pair<ll, int>> factorise(ll n) {
    vector<pair<ll, int>> f;
    for (ll p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;
        int e = 0;
        while (n % p == 0) { n /= p; ++e; }
        f.push_back({p, e});
    }
    if (n > 1) f.push_back({n, 1});               // what is left is one prime larger than sqrt of the rest
    return f;
}
// [endregion]

// [region count-by-formula]
// A divisor chooses an exponent 0..e for every prime, so the count is the product of (e + 1).
ll divisorCount(ll n) {
    ll count = 1;
    for (auto [p, e] : factorise(n)) count *= e + 1;
    return count;
}
// [endregion]

// [region sum-by-formula]
// Sum of the divisors: for each prime power the geometric sum 1 + p + ... + p^e, multiplied together.
ll divisorSum(ll n) {
    ll sum = 1;
    for (auto [p, e] : factorise(n)) {
        ll term = 1, power = 1;
        for (int i = 0; i < e; ++i) {
            power *= p;
            term += power;
        }
        sum *= term;
    }
    return sum;
}
// [endregion]

// [region count-all]
// The number of divisors of every number up to N, by letting each d add one to all of its multiples.
vector<int> divisorCounts(int N) {
    vector<int> cnt(N + 1, 0);
    for (int d = 1; d <= N; ++d)
        for (int m = d; m <= N; m += d) ++cnt[m];
    return cnt;
}
// [endregion]

// [region smallest-prime-factor]
// Smallest prime factor of every number up to N. Then a number factorises in about log n steps.
vector<int> smallestPrimeFactor(int N) {
    vector<int> spf(N + 1, 0);
    for (int i = 2; i <= N; ++i)
        if (spf[i] == 0)
            for (int m = i; m <= N; m += i)
                if (spf[m] == 0) spf[m] = i;
    return spf;
}
int countWithSpf(int n, const vector<int>& spf) {
    int count = 1;
    while (n > 1) {
        int p = spf[n], e = 0;
        while (n % p == 0) { n /= p; ++e; }
        count *= e + 1;
    }
    return count;
}
// [endregion]

// [region max-divisors]
// The most divisors any number up to limit can have. The best numbers use small primes with
// exponents that never increase, so a search over those shapes is enough.
int maxDivisors(ll limit) {
    static const int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
    int best = 1;
    function<void(int, ll, int, int)> go = [&](int i, ll value, int maxExp, int divisors) {
        best = max(best, divisors);
        if (i == 16) return;
        ll v = value;
        for (int e = 1; e <= maxExp; ++e) {
            if (v > limit / primes[i]) break;
            v *= primes[i];
            go(i + 1, v, e, divisors * (e + 1));
        }
    };
    go(0, 1, 64, 1);
    return best;
}
// [endregion]

int main() {
    cout << "| n | factorisation | divisors | sum of divisors |\n|---:|---|---:|---:|\n";
    for (ll n : {1LL, 12LL, 84LL, 360LL, 97LL, 1000000007LL, 999999999989LL, 720720LL}) {
        auto f = factorise(n);
        string text;
        for (auto [p, e] : f) text += (text.empty() ? "" : " x ") + to_string(p) + (e > 1 ? "^" + to_string(e) : "");
        if (text.empty()) text = "1";
        cout << "| " << n << " | " << text << " | " << divisorCount(n) << " | " << divisorSum(n) << " |\n";
    }
    assert(divisorCount(84) == 12 && divisorSum(84) == 224 && divisorCount(1) == 1 && divisorSum(1) == 1);
    assert(divisorCount(360) == 24 && divisorSum(360) == 1170);

    // Compare with plain counting.
    for (ll n = 1; n <= 5000; ++n) {
        ll cnt = 0, sum = 0;
        for (ll d = 1; d <= n; ++d)
            if (n % d == 0) { ++cnt; sum += d; }
        assert(divisorCount(n) == cnt && divisorSum(n) == sum);
    }
    cout << "\nThe formulas matched plain counting for every n up to 5000.\n\n";

    int N = 20000;
    vector<int> cnt = divisorCounts(N), spf = smallestPrimeFactor(N);
    for (int n = 1; n <= N; ++n) {
        assert(cnt[n] == divisorCount(n));
        assert(cnt[n] == countWithSpf(n, spf));
    }
    cout << "The divisor sieve and the smallest-prime-factor method agreed with the formula for every n up to " << N << ".\n\n";

    // Histogram: how many numbers up to 100 have exactly k divisors.
    map<int, vector<int>> by;
    vector<int> c100 = divisorCounts(100);
    for (int n = 1; n <= 100; ++n) by[c100[n]].push_back(n);
    cout << "Numbers up to 100, grouped by how many divisors they have.\n\n| divisors | how many numbers | the first few |\n|---:|---:|---|\n";
    for (auto& [k, v] : by) {
        string list;
        for (size_t i = 0; i < v.size() && i < 6; ++i) list += (i ? ", " : "") + to_string(v[i]);
        cout << "| " << k << " | " << v.size() << " | " << list << (v.size() > 6 ? ", ..." : "") << " |\n";
    }
    assert(by[2].size() == 25 && by[3] == (vector<int>{4, 9, 25, 49}));

    // Exactly 3 divisors: the square of a prime. Exactly 4: p * q or p^3.
    for (int n = 1; n <= N; ++n) {
        if (cnt[n] == 3) {
            auto f = factorise(n);
            assert(f.size() == 1 && f[0].second == 2);
        }
        if (cnt[n] == 4) {
            auto f = factorise(n);
            assert((f.size() == 2 && f[0].second == 1 && f[1].second == 1) || (f.size() == 1 && f[0].second == 3));
        }
    }
    cout << "\nExactly 3 divisors meant the square of a prime, and exactly 4 meant p * q or p^3, for every n up to " << N << ".\n\n";

    // Ordered ways to write n = a * b * c.
    cout << "Ordered triples (a, b, c) with a * b * c = n.\n\n| n | by the formula | by counting |\n|---:|---:|---:|\n";
    for (ll n : {1LL, 6LL, 12LL, 36LL, 60LL, 360LL}) {
        ll byFormula = 1;
        for (auto [p, e] : factorise(n)) byFormula *= (ll)(e + 1) * (e + 2) / 2;
        ll byCounting = 0;
        for (ll a = 1; a <= n; ++a)
            if (n % a == 0)
                for (ll b = 1; b <= n / a; ++b)
                    if ((n / a) % b == 0) ++byCounting;
        assert(byFormula == byCounting);
        cout << "| " << n << " | " << byFormula << " | " << byCounting << " |\n";
    }

    cout << "\nMost divisors of any number up to 10^k.\n\n| limit | most divisors |\n|---:|---:|\n";
    for (auto [limit, want] : vector<pair<ll, int>>{{100LL, 12}, {10000LL, 64}, {1000000LL, 240}, {1000000000LL, 1344}, {1000000000000LL, 6720}, {1000000000000000000LL, 103680}}) {
        int got = maxDivisors(limit);
        assert(got == want);
        cout << "| " << limit << " | " << got << " |\n";
    }
    int check = 0;
    for (int n = 1; n <= N; ++n) check = max(check, cnt[n]);
    assert(maxDivisors(N) == check);
    cout << "\nThe shape search matched the sieve for every limit tried up to " << N << ".\n";
}
