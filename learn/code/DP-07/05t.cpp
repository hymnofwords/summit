#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
int main() {
    std::vector<std::pair<int, long long>> items = {{3, 4}, {-2, 5}, {-1, 1}, {2, -1}};
    const long long none = -1000000;
    int lo = -3, hi = 5, off = 3;
    std::vector<long long> best(hi - lo + 1, none);
    best[off] = 0;
    std::cout << "| After ingredient |";
    for (int s = lo; s <= hi; ++s) std::cout << " " << (s < 0 ? "−" + std::to_string(-s) : std::to_string(s)) << " |";
    std::cout << "\n|---|";
    for (int s = lo; s <= hi; ++s) std::cout << "---|";
    std::cout << "\n";
    auto row = [&](const std::string& label) {
        std::cout << "| " << label << " |";
        for (auto v : best) std::cout << " " << (v == none ? std::string("·") : std::to_string(v)) << " |";
        std::cout << "\n";
    };
    row("none yet");
    for (auto [s, t] : items) {
        std::vector<long long> old = best;
        for (int x = 0; x < 9; ++x) if (x - s >= 0 && x - s < 9 && old[x - s] != none) best[x] = std::max(best[x], old[x - s] + t);
        row("(" + std::string(s < 0 ? "−" : "") + std::to_string(std::abs(s)) + ", " + std::string(t < 0 ? "−" : "") + std::to_string(std::llabs(t)) + ")");
    }
}
