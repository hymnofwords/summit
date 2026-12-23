#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
using ll = long long;
// [region snippet]
// relax(best, walk): best[j] becomes min over k <= j of best[k] + walk * (j - k). O(m).
void relax(std::vector<ll>& best, ll walk) {
    for (std::size_t j = 1; j < best.size(); ++j) best[j] = std::min(best[j], best[j - 1] + walk);
}
// [endregion]
int main() {
    int n, m;
    ll walk;
    std::cin >> n >> m >> walk;
    std::vector<ll> best(m, 0);
    for (int i = 0; i < n; ++i) {
        if (i) relax(best, walk);
        for (auto& b : best) { ll fee; std::cin >> fee; b += fee; }
    }
    std::cout << *std::min_element(best.begin(), best.end()) << '\n';
}
