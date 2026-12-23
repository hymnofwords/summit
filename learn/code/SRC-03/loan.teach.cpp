// "Equal monthly payments". Input: t, then t lines "v p m": a loan of v, a monthly interest rate of p percent, m months.
// Output: the equal monthly payment that clears the loan exactly after m months, with 6 decimals.
#include <cassert>
#include <iomanip>
#include <iostream>

// [region debt]
// The debt left after `months` months when you pay `payment` at the end of every month.
// Each month the bank first adds the interest, then your payment is taken off.
double debtLeft(double loan, double rate, int months, double payment) {
    double debt = loan;
    for (int k = 0; k < months; k++) debt = debt * (1 + rate) - payment;
    return debt;                                  // > 0: still owing; <= 0: paid off
}
// [endregion]

// [region payment]
// Smallest payment that clears the loan. "Is this payment enough?" is no ... no yes ... yes.
double monthlyPayment(double loan, double rate, int months) {
    double lo = 0;                                // paying nothing: not enough (needs loan > 0)
    double hi = loan * (1 + rate);                // paying everything in month 1: enough
    assert(debtLeft(loan, rate, months, lo) > 0);     // check the walls before trusting them
    assert(debtLeft(loan, rate, months, hi) <= 0);
    for (int round = 0; round < 100; round++) {   // a fixed number of rounds: always ends
        double mid = lo + (hi - lo) / 2;
        if (debtLeft(loan, rate, months, mid) <= 0) hi = mid;   // enough: the yes-marker moves
        else lo = mid;                                          // not enough: the no-marker moves
    }
    return hi;                                    // lo and hi now agree to the last digit a double has
}
// [endregion]

int main() {
    int t;
    std::cin >> t;
    std::cout << std::fixed << std::setprecision(6);  // without this, cout prints only 6 significant digits
    for (int i = 0; i < t; i++) {
        double loan, percent;
        int months;
        std::cin >> loan >> percent >> months;
        std::cout << monthlyPayment(loan, percent / 100, months) << '\n';
    }
    return 0;
}
