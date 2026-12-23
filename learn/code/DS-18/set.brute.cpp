#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    std::vector<int> a;                       // always sorted
    while (q--) {
        int type, x;
        std::cin >> type >> x;
        auto it = std::lower_bound(a.begin(), a.end(), x);
        int n = static_cast<int>(a.size());
        if (type == 1) a.insert(it, x);
        else if (type == 2) {
            bool found = it != a.end() && *it == x;
            if (found) a.erase(it);
            std::cout << found << '\n';
        } else if (type == 3) std::cout << it - a.begin() << '\n';
        else if (x < 0 || x > n || (type == 4 && x == n)) std::cout << "none\n";
        else if (type == 4) std::cout << a[x] << '\n';
        else std::cout << std::accumulate(a.begin(), a.begin() + x, 0LL) << '\n';
    }
    std::cout << a.size() << '\n';
}
