#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    while (q--) {
        int type, l, r, x;
        std::cin >> type >> l >> r >> x;
        std::vector<int> s(a.begin() + l, a.begin() + r + 1);
        std::sort(s.begin(), s.end());
        long long count = 0, total = 0;
        for (int v : s) if (v <= x) { ++count; total += v; }
        auto it = std::lower_bound(s.begin(), s.end(), x);
        if (type == 1) std::cout << count << '\n';
        if (type == 2) { if (it == s.end()) std::cout << "-\n"; else std::cout << *it << '\n'; }
        if (type == 3) std::cout << s[x - 1] << '\n';
        if (type == 4) std::cout << total << '\n';
    }
}
