// SRC-01.02: count the candidates before you write the search.
#include <bits/stdc++.h>
using namespace std;

// [region count-candidates]
// How many candidates does each kind of search have? long double never overflows here.
long double pairsOf(int n) { return n * (n - 1.0L) / 2; }                    // choose 2 of n
long double triplesOf(int n) { return n * (n - 1.0L) * (n - 2.0L) / 6; }     // choose 3 of n
long double subsetsOf(int n) { return powl(2.0L, n); }                       // every subset
long double permutationsOf(int n) {                                          // every order
    long double f = 1;
    for (int i = 2; i <= n; ++i) f *= i;
    return f;
}

const long double STEPS_PER_SECOND = 1e8L;                                   // rule of thumb for simple steps
bool fits(long double candidates, long double costEach, long double seconds = 1) {
    return candidates * costEach <= STEPS_PER_SECOND * seconds;
}
// [endregion]

// [region incremental]
// Count subsets whose sum is at most `limit`, and count the additions used. Two ways to do the test.
struct Counted { long long subsets = 0, additions = 0; };

Counted sumEachTime(const vector<int>& a, long long limit) {          // test = add up the whole subset: n steps
    Counted r;
    int n = a.size();
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long sum = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) { sum += a[i]; ++r.additions; }
        if (sum <= limit) ++r.subsets;
    }
    return r;
}

void carrySum(const vector<int>& a, int k, long long sum, long long limit, Counted& r) {   // test = one comparison
    if (k == (int)a.size()) {
        if (sum <= limit) ++r.subsets;
        return;
    }
    carrySum(a, k + 1, sum, limit, r);                 // leave a[k] out: no addition
    ++r.additions;
    carrySum(a, k + 1, sum + a[k], limit, r);          // take it: one addition, shared by every subset below
}
// [endregion]

static string show(long double v) {
    char b[40];
    if (v < 1e12L) snprintf(b, sizeof b, "%.0Lf", v);
    else snprintf(b, sizeof b, "%.1Le", v);
    return b;
}

int main() {
    cout << "| n | pairs | triples | subsets 2^n | orders n! |\n|---:|---:|---:|---:|---:|\n";
    for (int n : {8, 10, 12, 15, 20, 25, 30})
        cout << "| " << n << " | " << show(pairsOf(n)) << " | " << show(triplesOf(n)) << " | " << show(subsetsOf(n))
             << " | " << show(permutationsOf(n)) << " |\n";

    cout << "\nIf checking one candidate costs n steps, does the whole search fit in one second?\n\n";
    cout << "| n | subsets (2^n times n) | orders (n! times n) |\n|---:|:---:|:---:|\n";
    for (int n : {10, 15, 18, 20, 22, 25})
        cout << "| " << n << " | " << (fits(subsetsOf(n), n) ? "yes" : "no") << " | " << (fits(permutationsOf(n), n) ? "yes" : "no") << " |\n";
    cout << "\n| n for orders | n! times n | fits |\n|---:|---:|:---:|\n";
    for (int n : {8, 9, 10, 11, 12})
        cout << "| " << n << " | " << show(permutationsOf(n) * n) << " | " << (fits(permutationsOf(n), n) ? "yes" : "no") << " |\n";

    cout << "\n| n | subsets | additions, sum each subset | additions, carry the sum |\n|---:|---:|---:|---:|\n";
    for (int m : {10, 14, 18}) {
        vector<int> a(m);
        for (int i = 0; i < m; ++i) a[i] = i % 5 + 1;
        Counted slow = sumEachTime(a, 20), fast;
        carrySum(a, 0, 0, 20, fast);
        assert(slow.subsets == fast.subsets);
        cout << "| " << m << " | " << slow.subsets << " of " << (1 << m) << " | " << slow.additions << " | " << fast.additions << " |\n";
    }

    // Measured counts agree with the formulas.
    long long masks = 0;
    for (int m = 0; m < (1 << 20); ++m) ++masks;
    vector<int> p(8);
    iota(p.begin(), p.end(), 0);
    long long orders = 0;
    do ++orders; while (next_permutation(p.begin(), p.end()));
    long long pairs = 0;
    for (int i = 0; i < 30; ++i) for (int j = i + 1; j < 30; ++j) ++pairs;
    assert(masks == (long long)subsetsOf(20) && orders == (long long)permutationsOf(8) && pairs == (long long)pairsOf(30));
    cout << "\nmeasured: " << masks << " masks for n = 20, " << orders << " orders for n = 8, " << pairs << " pairs for n = 30\n";
}
