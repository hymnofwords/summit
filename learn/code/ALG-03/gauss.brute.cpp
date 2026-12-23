#include <iostream>
#include <set>
#include <vector>
using U = unsigned long long;
std::set<U> span(const std::vector<U>& v) {
    std::set<U> s{0};
    for (U x : v) {
        auto t = s;
        for (U y : s) t.insert(x ^ y);
        s = t;
    }
    return s;
}
int main() {
    int k, m;
    std::cin >> k >> m;
    std::vector<U> rows(k);
    for (auto& r : rows) std::cin >> r;
    U count = 0;
    for (U x = 0; x < (1ULL << m); ++x) {
        bool ok = true;
        for (U r : rows) ok &= (__builtin_popcountll(r & x) & 1) == static_cast<int>((r >> m) & 1);
        count += ok;
    }
    std::cout << count << '\n';
    std::vector<U> a(rows.begin(), rows.begin() + k / 2), b(rows.begin() + k / 2, rows.end());
    auto sa = span(a), sb = span(b);
    U both = 0;
    for (U x : sa) both += sb.count(x);
    int d = 0;
    while ((1ULL << d) < both) ++d;
    std::cout << d << '\n';
}
