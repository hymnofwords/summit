#include <iostream>
#include <vector>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& v : a) std::cin >> v;
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) { int i; std::cin >> i; std::cin >> a[i]; continue; }
        long long x, total = 0;
        std::cin >> x;
        int answer = -1;
        for (int i = 0; i < n && answer < 0; ++i) { total += a[i]; if (total >= x) answer = i; }
        std::cout << answer << '\n';
    }
}
