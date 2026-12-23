#include <iostream>
#include <map>
#include <queue>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> s(n);
    for (int& x : s) std::cin >> x;
    std::map<std::vector<int>, int> d{{s, 0}};
    std::queue<std::vector<int>> q;
    q.push(s);
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        bool flat = true;
        for (int x : v) flat &= x == v[0];
        if (flat) { std::cout << d[v] << '\n'; return 0; }
        for (int i = 0; i < n; ++i)
            for (int j : {i - 1, i + 1}) {
                if (j < 0 || j >= n || v[i] == 0) continue;
                auto w = v;
                --w[i];
                ++w[j];
                if (d.emplace(w, d[v] + 1).second) q.push(w);
            }
    }
    std::cout << -1 << '\n';
}
