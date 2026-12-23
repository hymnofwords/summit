#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    std::function<int(int)> find = [&](int x) { return label[x] == x ? x : label[x] = find(label[x]); };
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [a, b] : edges) {
        std::cin >> a >> b;
        --a, --b;
        label[find(a)] = find(b);
    }
    std::string s;
    std::cin >> s;
    std::vector<int> parity(n, 0);
    int groups = 0;
    for (int v = 0; v < n; ++v) {
        parity[find(v)] ^= s[v] - '0';
        groups += find(v) == v;
    }
    for (int p : parity)
        if (p) {
            std::cout << 0 << '\n';
            return 0;
        }
    long long ways = 1;
    for (int i = 0; i < m - n + groups; ++i) ways = ways * 2 % 1000000007;
    std::cout << ways << '\n';
}
