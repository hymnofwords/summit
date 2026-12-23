#include <iostream>
#include <map>
#include <set>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<unsigned long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::map<unsigned long long, long long> ways;
    std::set<unsigned long long> nonempty;
    unsigned long long sum = 0;
    for (int m = 0; m < (1 << n); ++m) {
        unsigned long long v = 0;
        for (int i = 0; i < n; ++i)
            if ((m >> i) & 1) v ^= a[i];
        ++ways[v];
        if (m) nonempty.insert(v);
        sum = (sum + v % 998244353) % 998244353;
    }
    long long each = ways.begin()->second;
    for (auto [v, w] : ways)
        if (w != each) each = -1;
    std::cout << ways.size() << ' ' << nonempty.size() << ' ' << each << ' ' << sum << '\n';
}
