#include <functional>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> label(n), degree(n, 0), odd(n, 0);
    std::iota(label.begin(), label.end(), 0);
    std::function<int(int)> find = [&](int x) { return label[x] == x ? x : label[x] = find(label[x]); };
    for (int i = 0; i < m; ++i) {
        int a, b;
        std::cin >> a >> b;
        --a, --b;
        ++degree[a], ++degree[b];
        label[find(a)] = find(b);
    }
    for (int v = 0; v < n; ++v) odd[find(v)] += degree[v] % 2;
    long long strokes = 0;
    for (int v = 0; v < n; ++v)
        if (find(v) == v && (degree[v] > 0)) strokes += odd[v] ? odd[v] / 2 : 1;
    std::cout << strokes << '\n';
}
