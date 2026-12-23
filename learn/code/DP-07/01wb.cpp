#include <climits>
#include <cstdlib>
#include <iostream>
#include <vector>
int main() {
    int n, m;
    long long w;
    std::cin >> n >> m >> w;
    std::vector<long long> best(m), row(m);
    for (auto& v : best) std::cin >> v;
    for (int i = 1; i < n; ++i) {
        for (auto& v : row) std::cin >> v;
        std::vector<long long> next(m, LLONG_MAX);
        for (int j = 0; j < m; ++j)
            for (int k = 0; k < m; ++k)
                if (best[k] + w * std::abs(j - k) + row[j] < next[j]) next[j] = best[k] + w * std::abs(j - k) + row[j];
        best = next;
    }
    long long answer = LLONG_MAX;
    for (auto v : best) if (v < answer) answer = v;
    std::cout << answer << '\n';
}
