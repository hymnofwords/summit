#include <iostream>
#include <set>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    const long long P = 2147483647;
    long long m;
    int k, n, q;
    std::cin >> m >> k >> n >> q;
    std::vector<long long> a(k), b(k);
    for (int i = 0; i < k; ++i) std::cin >> a[i] >> b[i];
    std::vector<bool> bit(m, false);
    std::set<long long> inserted;
    while (n--) {
        long long x;
        std::cin >> x;
        inserted.insert(x);
        for (int i = 0; i < k; ++i) bit[(a[i] * x + b[i]) % P % m] = true;
    }
    int wrong = 0;
    while (q--) {
        long long x;
        std::cin >> x;
        bool maybe = true;
        for (int i = 0; i < k; ++i) maybe = maybe && bit[(a[i] * x + b[i]) % P % m];
        std::cout << (maybe ? "MAYBE\n" : "NO\n");
        wrong += maybe && !inserted.count(x);
    }
    std::cout << wrong << '\n';
}
