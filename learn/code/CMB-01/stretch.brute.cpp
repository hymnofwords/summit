// Brute force for "A multiple-of-n stretch": tries stretches by length, then by start. O(n^2).
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) std::cin >> a[i];
    for (int len = 1; len <= n; len++)
        for (int l = 1; l + len - 1 <= n; l++) {
            long long s = 0;
            for (int i = l; i < l + len; i++) s += a[i];
            if (s % n == 0) { std::cout << l << ' ' << l + len - 1 << '\n'; return 0; }
        }
    std::cout << "-1 -1\n";             // never happens: the pigeonhole principle says so
    return 0;
}
