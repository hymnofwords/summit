// Prints the trace for SRC-03.04: the square root of 2 by bisection on [1, 2].
#include <cmath>
#include <iomanip>
#include <iostream>
int main() {
    double lo = 1, hi = 2;                       // 1 * 1 = 1 <= 2: a "no"; 2 * 2 = 4 > 2: a "yes"
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "| Round | lo | hi | mid | mid × mid | Too big? (> 2) | Move | Gap hi − lo afterwards |\n|---:|---:|---:|---:|---:|---|---|---:|\n";
    for (int round = 1; round <= 100; round++) {
        double mid = lo + (hi - lo) / 2;
        bool big = mid * mid > 2;
        if (round <= 8)
            std::cout << "| " << round << " | " << lo << " | " << hi << " | " << mid << " | " << mid * mid << " | " << (big ? "yes" : "no")
                      << " | " << (big ? "hi = mid" : "lo = mid") << " | " << (big ? mid - lo : hi - mid) << " |\n";
        if (big) hi = mid; else lo = mid;
        if (round == 20) std::cout << "\nAfter 20 rounds: lo = " << std::setprecision(10) << lo << ", hi = " << hi << ", gap = " << std::scientific << std::setprecision(3) << hi - lo << std::fixed << ".\n";
    }
    std::cout << std::setprecision(17) << "After 100 rounds: lo = " << lo << " and hi = " << hi << ".\nThe library's sqrt(2) is " << std::sqrt(2.0)
              << ". lo and hi are " << (hi == std::nextafter(lo, 3.0) ? "neighbouring doubles" : (hi == lo ? "equal" : "further apart")) << ".\n";
}
