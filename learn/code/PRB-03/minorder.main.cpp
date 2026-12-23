#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
// Over every ordering of the universe: how often do sets A and B share their first item?
int main() {
    int u, a, b;
    std::cin >> u >> a >> b;  // a and b are bit masks over the universe
    std::vector<int> order(u);
    std::iota(order.begin(), order.end(), 0);
    long long same = 0, all = 0;
    do {
        int first_a = -1, first_b = -1;
        for (int x : order) {
            if (first_a < 0 && (a >> x & 1)) first_a = x;
            if (first_b < 0 && (b >> x & 1)) first_b = x;
        }
        same += first_a == first_b;
        ++all;
    } while (std::next_permutation(order.begin(), order.end()));
    long long g = std::gcd(same, all);
    std::cout << same / g << '/' << all / g << '\n';
}
