#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    long long d;
    std::cin >> n >> d;
    std::vector<int> w(n);
    std::vector<long long> v(n);
    int total = 0;
    for (int i = 0; i < n; ++i) { std::cin >> w[i] >> v[i]; total += w[i]; }
    if (d < -total || d > total) { std::cout << "IMPOSSIBLE\n"; return 0; }
    const long long none = -(1LL << 60);
    std::vector<long long> best(2 * total + 1, none);
    best[total] = 0;
    for (int i = 0; i < n; ++i) {
        auto next = best;
        for (int x = 0; x <= 2 * total; ++x) {
            if (x >= w[i]) next[x] = std::max(next[x], best[x - w[i]] + v[i]);
            if (x + w[i] <= 2 * total) next[x] = std::max(next[x], best[x + w[i]] + v[i]);
        }
        best.swap(next);
    }
    long long answer = best[total + d];
    if (answer < none / 2) std::cout << "IMPOSSIBLE\n";
    else std::cout << answer << '\n';
}
