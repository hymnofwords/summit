#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> s(n), t(n);
    for (int i = 0; i < n; ++i) std::cin >> s[i] >> t[i];
    long long best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long a = 0, b = 0;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) { a += s[i]; b += t[i]; }
        if (a == 0) best = std::max(best, b);
    }
    std::cout << best << '\n';
}
