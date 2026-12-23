// Counts each window afresh with a map.
#include <algorithm>
#include <iostream>
#include <map>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    while (q--) {
        int l1, r1, l2, r2, total = 0;
        std::cin >> l1 >> r1 >> l2 >> r2;
        std::map<int, int> first, second;
        for (int i = l1; i <= r1; ++i) ++first[a[i - 1]];
        for (int i = l2; i <= r2; ++i) ++second[a[i - 1]];
        for (auto [value, count] : first) total += std::min(count, second[value]);
        std::cout << total << '\n';
    }
}
