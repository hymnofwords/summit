#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    std::vector<int> v;
    while (q--) {
        int c, x;
        std::cin >> c >> x;
        auto it = std::lower_bound(v.begin(), v.end(), x);
        bool there = it != v.end() && *it == x;
        if (c == 1) {
            std::cout << !there << '\n';
            if (!there) v.insert(it, x);
        } else if (c == 2) {
            std::cout << there << '\n';
            if (there) v.erase(it);
        } else if (c == 3) std::cout << there << '\n';
        else if (c == 4) std::cout << (it - v.begin()) << '\n';
        else if (x < static_cast<int>(v.size())) std::cout << v[x] << '\n';
        else std::cout << "none\n";
    }
}
