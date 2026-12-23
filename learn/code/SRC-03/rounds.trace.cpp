// Prints the table for SRC-03.04: how many halvings shrink a gap G below a precision p.
// The count is found by halving, and compared with the formula log2(G / p) rounded up.
#include <cmath>
#include <iostream>
int main() {
    struct Row { const char* gap; double g; const char* prec; double p; };
    Row rows[] = {{"1", 1, "10^-6", 1e-6}, {"1", 1, "10^-9", 1e-9}, {"1,100", 1100, "10^-9", 1e-9},
                  {"10^6", 1e6, "10^-6", 1e-6}, {"10^9", 1e9, "10^-7", 1e-7}, {"10^18", 1e18, "1", 1}};
    std::cout << "| Starting gap | Precision wanted | Halvings needed | log₂(gap / precision), rounded up |\n|---:|---:|---:|---:|\n";
    for (const Row& r : rows) {
        double g = r.g;
        int count = 0;
        while (g > r.p) { g /= 2; count++; }
        std::cout << "| " << r.gap << " | " << r.prec << " | " << count << " | " << (int)std::ceil(std::log2(r.g / r.p)) << " |\n";
    }
}
