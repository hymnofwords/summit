// Small helpers used in the MTH-02 article. Compile only: every claim is also checked by an assert in main.
#include <bits/stdc++.h>
using namespace std;

// [region forall-exists]
// "For all x in a, P(x)" is all_of. "There is an x in a with P(x)" is any_of.
// Their negations swap the quantifier: not (for all P) == (exists not P).
template <class P>
bool forAll(const vector<int>& a, P p) { return all_of(a.begin(), a.end(), p); }

template <class P>
bool exists(const vector<int>& a, P p) { return any_of(a.begin(), a.end(), p); }
// [endregion]

// [region rule-check]
// Index of the first element that breaks "if cond(a[i]) then concl(a[i])", or -1 if the rule holds.
template <class C, class Q>
int firstBreak(const vector<int>& a, C cond, Q concl) {
    for (int i = 0; i < (int)a.size(); ++i)
        if (cond(a[i]) && !concl(a[i])) return i;       // only (true, false) breaks a promise
    return -1;
}
// [endregion]

// [region contra-pair]
// A claim and its contrapositive, as two separate functions that must always agree.
bool claim(int n) { return !(n * n % 2 == 0) || n % 2 == 0; }          // n*n even  implies  n even
bool contrapositive(int n) { return !(n % 2 != 0) || n * n % 2 != 0; } // n odd     implies  n*n odd
// [endregion]

// [region invariant-loop]
// Sum of an array with the loop invariant written down: after i rounds, total is the sum of the first i numbers.
long long sumWithInvariant(const vector<int>& a) {
    long long total = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        assert(total == accumulate(a.begin(), a.begin() + (long)i, 0LL));    // invariant, true before round i
        total += a[i];
    }
    assert(total == accumulate(a.begin(), a.end(), 0LL));                    // invariant plus "loop is over" gives the goal
    return total;
}
// [endregion]

int main() {
    vector<int> a = {3, -1, 4, 1, -5, 9};
    auto neg = [](int x) { return x < 0; };
    auto notNeg = [](int x) { return x >= 0; };
    assert(!forAll(a, notNeg) == exists(a, neg));          // not (for all) == exists not
    assert(!exists(a, neg) == forAll(a, notNeg));          // not (exists) == for all not
    assert(firstBreak(a, [](int x) { return x % 2 != 0; }, [](int x) { return x > 0; }) == 1);
    assert(firstBreak(a, [](int x) { return x > 100; }, [](int) { return false; }) == -1);   // empty condition: nothing breaks
    for (int n = -100; n <= 100; ++n) assert(claim(n) == contrapositive(n));
    assert(sumWithInvariant(a) == 11);
    cout << "snippets ok\n";
}
