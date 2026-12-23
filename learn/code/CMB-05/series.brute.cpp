#include <iostream>
#include <utility>
#include <vector>
std::vector<std::pair<int, int>> kind;
long long ways(std::size_t i, int left, int skip) {
    if (i == kind.size()) return left == 0;
    if (static_cast<int>(i) == skip) return ways(i + 1, left, skip);
    long long total = 0;
    for (int c = 0; c <= kind[i].second && c * kind[i].first <= left; ++c)
        total += ways(i + 1, left - c * kind[i].first, skip);
    return total;
}
int main() {
    int top, m;
    std::cin >> top >> m;
    kind.resize(m);
    for (auto& [w, c] : kind) std::cin >> w >> c;
    for (int skip = 0; skip < m; ++skip) std::cout << ways(0, top, skip) % 1000000007 << ' ';
    std::cout << ways(0, top, -1) % 1000000007 << '\n';
}
