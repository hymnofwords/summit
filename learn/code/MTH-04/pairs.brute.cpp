#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<long long> a(n), b(n);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    std::sort(b.begin(), b.end());
    long long lo = LLONG_MAX, hi = LLONG_MIN;
    do {
        long long s = 0;
        for (int i = 0; i < n; ++i) s += a[i] * b[i];
        lo = std::min(lo, s);
        hi = std::max(hi, s);
    } while (std::next_permutation(b.begin(), b.end()));
    std::cout << lo << ' ' << hi << '\n';
}
