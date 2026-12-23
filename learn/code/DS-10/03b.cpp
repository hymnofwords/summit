#include <iostream>
#include <set>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    while (q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << std::set<int>(a.begin() + l, a.begin() + r + 1).size() << '\n';
    }
}
