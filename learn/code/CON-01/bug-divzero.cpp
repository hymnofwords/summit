// CON-01.05 Runtime error: "Split the bill". n people share a bill of b coins; print each share,
// rounded down. The statement says 0 <= n and "if nobody came, print 0". This program forgot that case.
#include <iostream>
int main() {
    int n, bill;
    std::cin >> n >> bill;
    std::cout << bill / n << "\n";               // n = 0: division by zero
    return 0;
}
