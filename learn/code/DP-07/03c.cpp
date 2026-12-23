#include <algorithm>
#include <array>
#include <iostream>
#include <vector>
using ll = long long;
int main() {
    int n, limit;
    ll gap;
    std::cin >> n >> limit >> gap;
    std::vector<std::array<ll, 3>> jobs(n);            // {end, start, pay}: sorting orders by end
    for (auto& [end, start, pay] : jobs) std::cin >> start >> end >> pay;
    std::sort(jobs.begin(), jobs.end());
    // [region snippet]
    // If limit >= n the limit never binds: one table, updated in place, O(n log n).
    if (limit >= n) {
        std::vector<ll> best(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            auto [end, start, pay] = jobs[i];
            auto cut = std::upper_bound(jobs.begin(), jobs.begin() + i, start - gap,
                                        [](ll t, const std::array<ll, 3>& j) { return t < j[0]; });
            best[i + 1] = std::max(best[i], best[cut - jobs.begin()] + pay);
        }
        std::cout << best[n] << '\n';
        return 0;
    }
    // [endregion]
    std::vector<ll> fewer(n + 1, 0), now(n + 1, 0);
    while (limit--) {
        for (int i = 0; i < n; ++i) {
            auto [end, start, pay] = jobs[i];
            auto cut = std::upper_bound(jobs.begin(), jobs.begin() + i, start - gap,
                                        [](ll t, const std::array<ll, 3>& j) { return t < j[0]; });
            now[i + 1] = std::max(now[i], fewer[cut - jobs.begin()] + pay);
        }
        fewer = now;
    }
    std::cout << fewer[n] << '\n';
}
