#include <iostream>
#include <set>
#include <vector>
int main() {
    int n, k, m;
    std::cin >> n >> k >> m;
    std::vector<int> a(n), b(n);
    for (auto& x : a) std::cin >> x, x %= m;
    for (auto& x : b) std::cin >> x, x %= m;
    std::set<std::vector<int>> seen{a};
    std::vector<std::vector<int>> todo{a};
    while (!todo.empty()) {
        auto s = todo.back();
        todo.pop_back();
        for (int i = 0; i + k < n; ++i) {
            auto t = s;
            t[i] = (t[i] + 1) % m;
            t[i + k] = (t[i + k] + 1) % m;
            if (seen.insert(t).second) todo.push_back(t);
        }
    }
    std::cout << (seen.count(b) ? "YES" : "NO") << '\n';
}
