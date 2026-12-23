#include <iostream>
#include <set>
#include "rounds.hpp"
bool valid(const std::vector<std::vector<int>>& days, int n) {
    if (static_cast<int>(days.size()) != n - 1) return false;
    std::set<std::pair<int, int>> met;
    for (const auto& day : days) {
        if (static_cast<int>(day.size()) != n) return false;
        for (int p = 0; p < n; ++p) {
            int q = day[p];
            if (q < 0 || q >= n || q == p || day[q] != p) return false;
            if (p < q && !met.insert({p, q}).second) return false;
        }
    }
    return static_cast<int>(met.size()) == n * (n - 1) / 2;
}
int main() {
    int n;
    std::cin >> n;
    std::cout << (valid(timetable(n), n) && valid(timetable_xor(n), n) ? "OK" : "BROKEN") << '\n';
}
