#include <iostream>
#include <string>
#include "board.hpp"
int main() {
    int n;
    std::string own, after;
    std::cin >> n >> own >> after;
    std::vector<int> self(n), next(n);
    for (int i = 0; i < n; ++i) {
        self[i] = own[i] == '1';
        next[i] = after[i] == '1';
    }
    std::vector<long long> exact = seatings(n, self, next);
    std::cout << (exact[0] + exact[1]) % MOD << '\n';
}
