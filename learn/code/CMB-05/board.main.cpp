#include <iostream>
#include "board.hpp"
// Input: n, n flags (chair i refused), n flags (chair i+1 refused).
int main() {
    int n;
    std::cin >> n;
    std::vector<int> self(n), next(n);
    for (int& x : self) std::cin >> x;
    for (int& x : next) std::cin >> x;
    for (long long v : seatings(n, self, next)) std::cout << v << ' ';
    std::cout << '\n';
}
