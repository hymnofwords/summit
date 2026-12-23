#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::string text;
    std::cin >> n >> text;
    std::vector<std::array<int, 26>> go(1);
    std::vector<long long> price(1, -1);              // cheapest stamp ending at this node, -1 = none
    for (int i = 0; i < n; ++i) {
        std::string w;
        long long c;
        std::cin >> w >> c;
        int v = 0;
        for (char ch : w) {
            int x = ch - 'a';
            if (go[v][x] == 0) {
                go[v][x] = static_cast<int>(go.size());
                go.push_back({});
                price.push_back(-1);
            }
            v = go[v][x];
        }
        if (price[v] < 0 || c < price[v]) price[v] = c;
    }
    const int m = static_cast<int>(text.size());
    const long long NONE = -1;
    std::vector<long long> best(m + 1, NONE);
    best[m] = 0;
    for (int i = m - 1; i >= 0; --i) {
        for (int v = 0, j = i; j < m; ++j) {
            v = go[v][text[j] - 'a'];
            if (v == 0) break;
            if (price[v] >= 0 && best[j + 1] >= 0) {
                long long total = price[v] + best[j + 1];
                if (best[i] < 0 || total < best[i]) best[i] = total;
            }
        }
    }
    std::cout << best[0] << "\n";
}
