#include <iostream>
#include <set>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<unsigned long long> a(n + 1);
    for (int i = 1; i <= n; ++i) std::cin >> a[i];
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::set<unsigned long long> made{0};
        for (int i = l; i <= r; ++i) {
            auto next = made;
            for (auto v : made) next.insert(v ^ a[i]);
            made = next;
        }
        std::cout << *made.rbegin() << '\n';
    }
}
