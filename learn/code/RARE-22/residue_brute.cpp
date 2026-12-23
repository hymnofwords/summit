#include <iostream>
#include <set>
int main() {
    int n, q, limit;
    std::cin >> n >> q >> limit;
    std::set<int> s;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int x;
            std::cin >> x;
            if (!s.erase(x)) s.insert(x);
        } else {
            int k, r, total = 0;
            std::cin >> k >> r;
            for (int x : s) total += x % k == r;
            std::cout << total << '\n';
        }
    }
}
