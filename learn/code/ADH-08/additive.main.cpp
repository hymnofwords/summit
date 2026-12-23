#include <iostream>
#include "additive.hpp"
int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<Known> known(k);
    for (auto& z : known) { std::cin >> z.r >> z.c >> z.value; --z.r; --z.c; }
    std::vector<long long> a, b;
    if (!complete(n, m, known, a, b)) { std::cout << "NO\n"; return 0; }
    bool good = true;
    for (auto& z : known) good &= a[z.r] + b[z.c] == z.value;
    for (int i = 0; i + 1 < n; ++i)
        for (int j = 0; j + 1 < m; ++j)
            good &= (a[i] + b[j]) + (a[i + 1] + b[j + 1]) == (a[i] + b[j + 1]) + (a[i + 1] + b[j]);
    std::cout << (good ? "YES" : "BROKEN") << '\n';
}
