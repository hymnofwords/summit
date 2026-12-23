#include <iostream>
#include <vector>
#include <utility>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::pair<int, int>> p(n);
    for (auto& [x, y] : p) std::cin >> x >> y;
    while (q--) {
        int x1, x2, y1, y2, c = 0;
        std::cin >> x1 >> x2 >> y1 >> y2;
        for (auto [x, y] : p) c += x1 <= x && x <= x2 && y1 <= y && y <= y2;
        std::cout << c << '\n';
    }
}
