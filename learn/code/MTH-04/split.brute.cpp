#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int s, k;
    std::cin >> s >> k;
    // best[j][t]: largest product of j positive parts with sum t, exactly
    std::vector<std::vector<long long>> best(k + 1, std::vector<long long>(s + 1, -1));
    best[0][0] = 1;
    for (int j = 1; j <= k; ++j)
        for (int t = 1; t <= s; ++t)
            for (int p = 1; p <= t; ++p)
                if (best[j - 1][t - p] >= 0) best[j][t] = std::max(best[j][t], best[j - 1][t - p] * p);
    std::cout << best[k][s] % 1'000'000'007 << '\n';
}
