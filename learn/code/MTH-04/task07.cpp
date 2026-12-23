#include <iostream>
#include "cards.hpp"
int main() {
    int n;
    long long x;
    std::cin >> n >> x;
    std::vector<Card> cards(n);
    for (auto& c : cards) std::cin >> c.a >> c.b;
    std::cout << best_score(x, cards) << '\n';
}
