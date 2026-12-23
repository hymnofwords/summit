#include <iostream>
#include "gather.hpp"
int main() {
    int k;
    std::cin >> k;
    std::vector<long long> at(k);
    for (auto& x : at) std::cin >> x;
    std::vector<std::pair<int, int>> moves;
    long long count = fewest_moves(at);
    if (!gather(at, moves)) { std::cout << (count == -1 ? "-1" : "BROKEN") << '\n'; return 0; }
    auto now = at;
    for (auto [r, l] : moves) {
        if (r == l) { std::cout << "BROKEN\n"; return 0; }
        ++now[r];
        --now[l];
    }
    bool good = static_cast<long long>(moves.size()) == count;
    for (auto x : now) good &= x == now[0];
    if (good) std::cout << count << '\n';
    else std::cout << "BROKEN\n";
}
