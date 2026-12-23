#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> f(1 << n);
    for (auto& x : f) std::cin >> x;
    for (int m = 0; m < (1 << n); ++m) {
        long long t = 0;
        for (int s = 0; s < (1 << n); ++s)
            if ((s | m) == m) t += f[s];
        std::cout << t << ' ';
    }
    std::cout << '\n';
}
