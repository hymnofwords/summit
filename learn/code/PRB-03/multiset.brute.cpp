#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    while (q--) {
        int l1, r1, l2, r2;
        std::cin >> l1 >> r1 >> l2 >> r2;
        std::vector<int> x(a.begin() + l1, a.begin() + r1 + 1), y(a.begin() + l2, a.begin() + r2 + 1);
        std::sort(x.begin(), x.end());
        std::sort(y.begin(), y.end());
        std::cout << (x == y ? "YES" : "NO") << '\n';
    }
}
