// Prints the trace for SRC-03.04, Example problem E1: the first rounds of the payment search.
#include <iomanip>
#include <iostream>
double debtLeft(double loan, double rate, int months, double payment) {
    double debt = loan;
    for (int k = 0; k < months; k++) debt = debt * (1 + rate) - payment;
    return debt;
}
int main() {
    double loan = 12000, rate = 0.01;
    int months = 12;
    double lo = 0, hi = loan * (1 + rate);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "| Round | lo | hi | mid (payment tried) | Debt left after 12 months | Enough? | Move |\n|---:|---:|---:|---:|---:|---|---|\n";
    for (int round = 1; round <= 100; round++) {
        double mid = lo + (hi - lo) / 2;
        double left = debtLeft(loan, rate, months, mid);
        bool enough = left <= 0;
        if (round <= 8)
            std::cout << "| " << round << " | " << lo << " | " << hi << " | " << mid << " | " << left << " | " << (enough ? "yes" : "no") << " | "
                      << (enough ? "hi = mid" : "lo = mid") << " |\n";
        if (enough) hi = mid; else lo = mid;
    }
    std::cout << "\nAfter 100 rounds the payment is " << std::setprecision(6) << hi << ". With 2 decimals: " << std::setprecision(2) << hi
              << ". Paying " << std::setprecision(6) << hi << " every month leaves a debt of " << std::scientific << std::setprecision(2) << debtLeft(loan, rate, months, hi) << ".\n";
}
