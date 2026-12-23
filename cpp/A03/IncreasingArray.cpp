#include <iostream>
#include <vector>

using i64 = long long;

i64 min_nondecreasing_cost(const std::vector<i64>& a) {
    if (a.empty()) return 0;
    i64 cost = 0;
    i64 running_max = a[0];
    for (std::size_t i = 1; i < a.size(); ++i) {
        if (a[i] < running_max) {
            cost += running_max - a[i];
        } else {
            running_max = a[i];
        }
    }
    return cost;
}

i64 min_strictly_increasing_cost(const std::vector<i64>& a) {
    if (a.empty()) return 0;
    i64 cost = 0;
    i64 prev = a[0];
    for (std::size_t i = 1; i < a.size(); ++i) {
        if (a[i] <= prev) {
            i64 target = prev + 1;
            cost += target - a[i];
            prev = target;
        } else {
            prev = a[i];
        }
    }
    return cost;
}

#ifndef SUMMIT_TEST
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    if (!(std::cin >> n)) return 0;
    std::vector<i64> a(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i];
    std::cout << min_nondecreasing_cost(a) << '\n';
    return 0;
}
#endif
