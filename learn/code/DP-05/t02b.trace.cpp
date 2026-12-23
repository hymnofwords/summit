#include <iostream>
#include "written.hpp"
int main() {
    std::cout << "| First digit (tens) | Numbers below 30 | Sevens written after it | Sevens from the digit itself | Total |\n|---:|---:|---:|---:|---:|\n";
    Written w(29, 7);
    long long total = 0;
    for (int d = 0; d <= 2; ++d) {
        Tally t = w.go(1, d == 2);
        long long own = d == 7 ? t.numbers : 0;
        total += t.hits + own;
        std::cout << "| " << d << " | " << t.numbers << " | " << t.hits << " | " << own << " | " << t.hits + own << " |\n";
    }
    std::cout << "| all | 30 | | | " << total << " |\n\n";
    std::cout << "written_in(65, 80, 7) = " << written_in(65, 80, 7) << "\n\nwritten_in(1, 1000000000000000, 7) = "
              << written_in(1, 1000000000000000LL, 7) << "\n";
}
