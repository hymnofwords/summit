#include <algorithm>
#include <array>
#include <iostream>
#include <vector>
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<std::array<long long, 4>> a(n);          // end, start, setup, pay
    for (auto& j : a) std::cin >> j[1] >> j[0] >> j[2] >> j[3];
    std::sort(a.begin(), a.end());
    std::vector<long long> ends;
    for (auto& j : a) ends.push_back(j[0]);
    std::vector<int> before(n);
    for (int i = 0; i < n; ++i)
        before[i] = static_cast<int>(std::upper_bound(ends.begin(), ends.end(), a[i][1] - a[i][2]) - ends.begin());
    std::vector<long long> fewer(n + 1, 0), now(n + 1, 0);
    while (k--) {
        for (int i = 1; i <= n; ++i) now[i] = std::max(now[i - 1], fewer[before[i - 1]] + a[i - 1][3]);
        fewer = now;
    }
    std::cout << fewer[n] << '\n';
}
