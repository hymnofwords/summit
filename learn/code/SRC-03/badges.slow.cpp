// The slow way, used as the reference: compare each scan with every registered badge.
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> badges(n);
    for (auto& b : badges) std::cin >> b;
    // [region slow]
    for (int k = 0; k < q; k++) {
        long long scan;
        std::cin >> scan;
        bool found = false;
        for (int i = 0; i < n && !found; i++)       // up to n comparisons per scan
            if (badges[i] == scan) found = true;
        std::cout << (found ? "yes" : "no") << '\n';
    }
    // [endregion]
    return 0;
}
