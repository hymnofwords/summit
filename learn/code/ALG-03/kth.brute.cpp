#include <iostream>
#include <set>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<unsigned long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::set<unsigned long long> nonempty, all{0};
    for (int m = 1; m < (1 << n); ++m) {
        unsigned long long v = 0;
        for (int i = 0; i < n; ++i)
            if ((m >> i) & 1) v ^= a[i];
        nonempty.insert(v);
        all.insert(v);
    }
    std::vector<unsigned long long> list(nonempty.begin(), nonempty.end());
    while (q--) {
        unsigned long long k, x;
        std::cin >> k >> x;
        if (k > list.size()) std::cout << -1;
        else std::cout << list[k - 1];
        long long below = 0;
        for (auto v : all) below += v < x;
        std::cout << ' ' << below << '\n';
    }
}
