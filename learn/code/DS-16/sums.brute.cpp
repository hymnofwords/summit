#include <algorithm>
#include <iostream>
#include <set>
int main() {
    int k, target;
    std::cin >> k >> target;
    std::set<long long> totals{0};
    for (int i = 0; i < k; ++i) {
        int w, c;
        std::cin >> w >> c;
        std::set<long long> next;
        for (long long t : totals)
            for (int j = 0; j <= c; ++j) next.insert(t + 1LL * j * w);
        totals = next;
    }
    auto it = totals.upper_bound(target);
    --it;
    long long count = std::count_if(totals.begin(), totals.end(), [](long long t) { return t > 0 && t <= 100000; });
    std::cout << *it << ' ' << count << '\n';
}
