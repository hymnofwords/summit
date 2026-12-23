// Two small algorithms with their proofs written as asserts, then checked against a slow version on random input.
#include <bits/stdc++.h>
using namespace std;

// [region gcd-proved]
// Claim: gcd(a, b) is found by repeating (a, b) -> (b, a % b) until b is 0.
long long gcdProved(long long a, long long b) {
    long long g = std::gcd(a, b);               // used only to state the invariant
    while (b != 0) {
        assert(std::gcd(a, b) == g);            // invariant: the pair keeps the same gcd
        long long before = b;
        long long r = a % b;
        a = b;
        b = r;
        assert(b < before);                     // measure: b is a whole number that strictly shrinks
    }
    assert(a == g);                             // on exit b == 0, and gcd(a, 0) = a
    return a;
}
// [endregion]

// [region search-proved]
// Claim: returns the first index i in [0, n] with a[i] >= x (n if none), for a sorted vector a.
int lowerBound(const vector<int>& a, int x) {
    int lo = 0, hi = (int)a.size();
    while (lo < hi) {
        assert(lo == 0 || a[lo - 1] < x);       // invariant: everything left of lo is too small
        assert(hi == (int)a.size() || a[hi] >= x);   // invariant: hi and everything right of it is big enough
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1;
        else hi = mid;                          // the gap hi - lo shrinks every round, so the loop ends
    }
    return lo;                                  // lo == hi, and the two invariants pin the index down
}
// [endregion]

int main() {
    mt19937 rng(7);
    int gcdChecks = 0, searchChecks = 0;
    for (int t = 0; t < 20000; ++t) {
        long long a = rng() % 1000, b = rng() % 1000;
        if (gcdProved(a, b) != std::gcd(a, b)) { cout << "gcd mismatch\n"; return 1; }
        ++gcdChecks;
    }
    for (int t = 0; t < 20000; ++t) {
        int n = rng() % 12;
        vector<int> a(n);
        for (auto& v : a) v = rng() % 10;
        sort(a.begin(), a.end());
        int x = rng() % 12 - 1, slow = n;
        for (int i = 0; i < n; ++i)
            if (a[i] >= x) { slow = i; break; }
        if (lowerBound(a, x) != slow) { cout << "search mismatch\n"; return 1; }
        ++searchChecks;
    }
    cout << "gcdProved agreed with std::gcd on " << gcdChecks << " random pairs, all asserts held.\n";
    cout << "lowerBound agreed with a plain scan on " << searchChecks << " random sorted lists, all asserts held.\n";
}
