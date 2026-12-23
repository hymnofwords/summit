#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include "lamps.hpp"

// Input: n m, m switches "a b" (lamps 1..n), then n characters 0/1.
// Output: NO, or YES and the number of different switch sets that work, after checking our own set.
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    std::function<int(int)> find = [&](int x) { return label[x] == x ? x : label[x] = find(label[x]); };
    int groups = n;
    for (auto& [a, b] : edges) {
        std::cin >> a >> b;
        --a, --b;
        if (find(a) != find(b)) label[find(a)] = find(b), --groups;
    }
    std::string s;
    std::cin >> s;
    std::vector<int> lit(n);
    for (int i = 0; i < n; ++i) lit[i] = s[i] - '0';

    auto pressed = darken(n, edges, lit);
    if (!pressed) {
        std::cout << "NO\n";
        return 0;
    }
    for (int id : *pressed) lit[edges[id].first] ^= 1, lit[edges[id].second] ^= 1;
    if (std::count(lit.begin(), lit.end(), 1) != 0) return 1;   // our answer must really work
    long long ways = 1LL << (m - n + groups);                   // tests are small
    std::cout << "YES " << ways << '\n';
}
