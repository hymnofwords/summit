#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
int main() {
    std::vector<std::pair<int, int>> jobs = {{3, 5}, {2, 4}, {4, 2}};
    const int total = 9, none = 1000000;
    std::vector<int> least(total + 1, none);
    least[0] = 0;
    std::cout << "| After job (a, b) |";
    for (int x = 0; x <= total; ++x) std::cout << " " << x << " |";
    std::cout << "\n|---|";
    for (int x = 0; x <= total; ++x) std::cout << "---|";
    std::cout << "\n| none yet |";
    for (int v : least) std::cout << " " << (v == none ? std::string("·") : std::to_string(v)) << " |";
    std::cout << "\n";
    for (auto [a, b] : jobs) {
        for (int x = total; x >= 0; --x) least[x] = std::min(least[x] + b, x >= a ? least[x - a] : none);
        for (int& v : least) v = std::min(v, none);
        std::cout << "| (" << a << ", " << b << ") |";
        for (int v : least) std::cout << " " << (v == none ? std::string("·") : std::to_string(v)) << " |";
        std::cout << "\n";
    }
    int best = none;
    for (int x = 0; x <= total; ++x) best = std::min(best, std::max(x, least[x]));
    std::cout << "\nEarliest finish: " << best << "\n";
}
