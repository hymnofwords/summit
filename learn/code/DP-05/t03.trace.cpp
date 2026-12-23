#include <iostream>
#include "distinct.hpp"
#include "zeros.hpp"
int main() {
    long long n = 104;
    std::cout << "| First step | Meaning | Numbers below it | Zeros they write |\n|---|---|---:|---:|\n";
    Zeros z(n);
    auto a = z.go(1, false, false);
    std::cout << "| blank (digit 0, not started) | the numbers 0..99 | " << a.numbers << " | " << a.hits << " |\n";
    auto b = z.go(1, true, true);
    std::cout << "| digit 1, the limit | the numbers 100..104 | " << b.numbers << " | " << b.hits << " |\n";
    std::cout << "\ngo(0, tight, not started).hits = " << z.go(0, true, false).hits
              << ", plus 1 for the number 0: " << Zeros(n).count() << "\n\n";
    std::cout << "| n | distinct-digit numbers in [0, n] | zeros written in 0..n |\n|---:|---:|---:|\n";
    for (long long m : {0LL, 9LL, 10LL, 99LL, 100LL, 104LL, 1000LL})
        std::cout << "| " << m << " | " << Distinct(m).go(0, 0, true) << " | " << Zeros(m).count() << " |\n";
}
