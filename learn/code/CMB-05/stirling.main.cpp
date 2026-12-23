#include <iostream>
#include "stirling.hpp"
// Input: n m. Output: power sum, then S(m,k) and c(m,k) for k = 0..m, then S(m,k) again by formula.
int main() {
    long long n;
    int m;
    std::cin >> n >> m;
    Stirling s(m);
    std::cout << power_sum(n, m) << '\n';
    for (int k = 0; k <= m; ++k) std::cout << s.set[m][k] << ' ';
    std::cout << '\n';
    for (int k = 0; k <= m; ++k) std::cout << s.loop[m][k] << ' ';
    std::cout << '\n';
    for (int k = 0; k <= m; ++k) std::cout << set_number(m, k) << ' ';
    std::cout << '\n';
}
