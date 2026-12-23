#include <algorithm>
#include <iostream>
#include <vector>
struct J { long long s, e, p; };
int main() {
    int n, k;
    long long g, answer = 0;
    std::cin >> n >> k >> g;
    std::vector<J> a(n);
    for (auto& j : a) std::cin >> j.s >> j.e >> j.p;
    for (int mask = 0; mask < (1 << n); ++mask) {
        std::vector<J> t;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) t.push_back(a[i]);
        if (static_cast<int>(t.size()) > k) continue;
        std::sort(t.begin(), t.end(), [](const J& x, const J& y) { return x.s < y.s; });
        bool ok = true;
        long long sum = 0;
        for (std::size_t i = 0; i < t.size(); ++i) { sum += t[i].p; if (i && t[i].s < t[i - 1].e + g) ok = false; }
        if (ok) answer = std::max(answer, sum);
    }
    std::cout << answer << '\n';
}
