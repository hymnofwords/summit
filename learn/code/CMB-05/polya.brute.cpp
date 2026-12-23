#include <algorithm>
#include <bit>
#include <iostream>
#include <set>
#include <string>
#include <vector>
int main() {
    int n, flips;
    std::cin >> n >> flips;
    std::vector<std::set<std::string>> seen(n + 1);
    for (int mask = 0; mask < (1 << n); ++mask) {
        std::string s(n, '0');
        for (int i = 0; i < n; ++i)
            if ((mask >> i) & 1) s[i] = '1';
        std::string best = s;
        for (int side = 0; side <= flips; ++side) {
            std::string t = s;
            if (side) std::reverse(t.begin(), t.end());
            for (int r = 0; r < n; ++r) {
                std::rotate(t.begin(), t.begin() + 1, t.end());
                best = std::min(best, t);
            }
        }
        seen[std::popcount(static_cast<unsigned>(mask))].insert(best);
    }
    for (auto& s : seen) std::cout << s.size() << ' ';
    std::cout << '\n';
}
