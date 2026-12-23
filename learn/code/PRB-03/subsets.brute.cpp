#include <iostream>
#include <set>
#include <vector>
int main() {
    int n;
    long long m;
    std::cin >> n >> m;
    std::vector<long long> a(n);
    for (long long& v : a) std::cin >> v;
    std::set<long long> sums;
    bool found = false;
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long s = 0;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) s = (s + a[i]) % m;
        found = !sums.insert(s).second || found;
    }
    std::cout << (found ? "YES" : "NO") << '\n';
}
