#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    struct S { long long a, b, l, r; };
    std::vector<S> all;
    while (q--) {
        int op;
        long long a, b, l, r;
        std::cin >> op >> a;
        if (op == 1) {
            std::cin >> b >> l >> r;
            all.push_back({a, b, l, r});
        } else {
            bool found = false;
            long long best = 0;
            for (auto s : all)
                if (s.l <= a && a <= s.r && (!found || s.a * a + s.b < best)) {
                    best = s.a * a + s.b;
                    found = true;
                }
            if (found) std::cout << best << '\n';
            else std::cout << "none\n";
        }
    }
}
