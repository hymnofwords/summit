#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    std::vector<int> items;
    while (q--) {
        int type, x, y = 0;
        std::cin >> type >> x;
        if (type == 5) std::cin >> y;
        std::sort(items.begin(), items.end());
        int n = static_cast<int>(items.size());
        if (type == 1) items.push_back(x);
        if (type == 2) { auto it = std::find(items.begin(), items.end(), x); if (it != items.end()) items.erase(it); }
        if (type == 3) { if (x < 1 || x > n) std::cout << "-\n"; else std::cout << items[x - 1] << '\n'; }
        if (type == 4) {
            if (x < 0 || x > n) std::cout << "-\n";
            else { long long s = 0; for (int i = 0; i < x; ++i) s += items[i]; std::cout << s << '\n'; }
        }
        if (type == 5) std::cout << std::count_if(items.begin(), items.end(), [&](int v) { return v >= x && v <= y; }) << '\n';
    }
}
