#include <algorithm>
#include <cstdio>
#include <iostream>
#include <map>
#include <queue>
#include <vector>
int main() {
    int k;
    std::cin >> k;
    std::vector<int> s(k);
    for (auto& x : s) std::cin >> x;
    std::sort(s.begin(), s.end());
    int lo = s.front(), hi = s.back();
    std::map<std::vector<int>, int> d{{s, 0}};
    std::queue<std::vector<int>> q;
    q.push(s);
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        if (v.front() == v.back()) { std::cout << d[v] << '\n'; return 0; }
        for (int i = 0; i < k; ++i)
            for (int j = 0; j < k; ++j) {
                if (i == j || v[i] + 1 > hi || v[j] - 1 < lo) continue;
                auto w = v;
                ++w[i];
                --w[j];
                std::sort(w.begin(), w.end());
                if (d.emplace(w, d[v] + 1).second) q.push(w);
            }
    }
    std::cout << -1 << '\n';
}
