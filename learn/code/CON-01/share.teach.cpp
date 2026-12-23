// CON-01.05 "Split the bill", done right: the case n = 0 is handled first.
#include <iostream>
int main() {
    int n, bill;
    std::cin >> n >> bill;
    if (n == 0) std::cout << 0 << "\n";          // nobody came: the statement asks for 0
    else std::cout << bill / n << "\n";
    return 0;
}
