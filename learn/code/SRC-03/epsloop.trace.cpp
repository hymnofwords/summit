// Prints the trace for SRC-03.04: a loop "while (hi - lo > 1e-7)" near 10^12 never ends.
// The loop is capped at 200 rounds so that this program itself ends.
#include <cmath>
#include <iomanip>
#include <iostream>
int main() {
    double lo = 1e12, hi = 1e12 + 1;
    double target = 1e12 + 0.3;                  // the search looks for the largest x <= target
    std::cout << "| Round | lo − 10^12 | hi − 10^12 | Gap hi − lo |\n|---:|---:|---:|---:|\n";
    int round = 0;
    while (hi - lo > 1e-7 && round < 200) {
        double mid = lo + (hi - lo) / 2;
        if (mid > target) hi = mid; else lo = mid;
        round++;
        if (round <= 14 || round == 15 || round == 100 || round == 200)
            std::cout << "| " << round << " | " << std::setprecision(10) << std::fixed << lo - 1e12 << " | " << hi - 1e12 << " | "
                      << std::scientific << std::setprecision(3) << hi - lo << " |\n";
    }
    std::cout << std::scientific << std::setprecision(3) << "\nThe gap stops at " << hi - lo << ". The next double after 10^12 is 10^12 + "
              << std::nextafter(1e12, 2e12) - 1e12 << " (that is 2^-13), so no two doubles near 10^12 are closer than that. The condition gap > 1e-7 stays true: the loop was still running after "
              << round << " rounds.\n";
}
