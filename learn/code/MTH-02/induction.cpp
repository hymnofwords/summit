// Two inductions, written as programs: a formula, and an amount that can be paid with 3-coins and 5-coins.
#include <bits/stdc++.h>
using namespace std;

// [region step-check]
// S(n): 1 + 3 + 5 + ... + (2n-1) = n*n.   The step goes from S(n) to S(n+1) by adding the next odd number.
bool stepHolds(long long n) {
    long long before = n * n;                  // what S(n) says the sum is
    long long next = 2 * (n + 1) - 1;          // the new term
    return before + next == (n + 1) * (n + 1); // must equal what S(n+1) says
}
// [endregion]

// [region coins]
// Strong induction: every amount from 8 up is a sum of 3s and 5s.
// Base cases 8, 9, 10 are written out; every larger n is (n - 3) plus one more 3-coin.
pair<int, int> pay(int n) {                      // returns {threes, fives}
    if (n == 8) return {1, 1};
    if (n == 9) return {3, 0};
    if (n == 10) return {0, 2};
    auto [t, f] = pay(n - 3);                    // n - 3 >= 8, so it is already covered
    return {t + 1, f};
}
// [endregion]

int main() {
    bool ok = true;
    for (long long n = 0; n <= 1000000; ++n) ok = ok && stepHolds(n);
    cout << "Step of the odd-sum formula holds for n = 0 to 1000000: " << (ok ? "yes" : "no") << "\n\n";
    cout << "| amount | threes | fives |\n|---:|---:|---:|\n";
    for (int n : {8, 9, 10, 11, 12, 13, 14, 15, 23, 58}) {
        auto [t, f] = pay(n);
        cout << "| " << n << " | " << t << " | " << f << " |\n";
    }
    bool all = true;
    for (int n = 8; n <= 3000; ++n) {
        auto [t, f] = pay(n);
        if (3 * t + 5 * f != n) all = false;
    }
    cout << "\nEvery amount from 8 to 3000 is paid exactly: " << (all ? "yes" : "no") << "\n";
}
