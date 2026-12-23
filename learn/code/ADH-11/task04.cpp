#include <iostream>
#include "rounds.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> goal(n);
    for (int& g : goal) std::cin >> g, --g;
    std::cout << twoRounds(goal).size() << '\n';
}
