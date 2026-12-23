// Prints the table for SRC-03.04: how cout shows the same double with and without fixed and setprecision.
#include <iomanip>
#include <iostream>
#include <sstream>
int main() {
    double values[] = {1066.185464, 1050000.0, 0.0028284, 1.41421356237};
    std::cout << "| Value stored | Plain `cout << x` | `fixed << setprecision(2)` | `fixed << setprecision(6)` |\n|---|---|---|---|\n";
    for (double v : values) {
        std::ostringstream plain, two, six, stored;
        plain << v;
        two << std::fixed << std::setprecision(2) << v;
        six << std::fixed << std::setprecision(6) << v;
        stored << std::setprecision(12) << v;
        std::cout << "| " << stored.str() << " | " << plain.str() << " | " << two.str() << " | " << six.str() << " |\n";
    }
}
