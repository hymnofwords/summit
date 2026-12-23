#include <algorithm>
#include <iostream>
#include <vector>
using i64 = long long;

i64 earliest(const std::vector<i64>& period, i64 target) {
    if (target == 0) return 0;
    // CSES bounds give fastest * target <= 10^18.
    i64 lo = 0, hi = *std::min_element(period.begin(), period.end()) * target;
    auto enough = [&](i64 t) {
        i64 left = target;
        for (i64 p : period) {
            if (t / p >= left) return true;
            left -= t / p;
        }
        return false;
    };
    while (hi - lo > 1) {
        i64 mid = lo + (hi - lo) / 2;
        if (enough(mid)) hi = mid;
        else lo = mid;
    }
    return hi;
}

#ifndef SUMMIT_TEST
int main() {
    int n;
    i64 target;
    if (!(std::cin >> n >> target)) return 0;
    std::vector<i64> period(n);
    for (i64& p : period) std::cin >> p;
    std::cout << earliest(period, target) << '\n';
}
#endif
