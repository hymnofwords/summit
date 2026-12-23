#include <iostream>
#include "intersect.hpp"
#include "oracles.hpp"

// Input: left right m, then m edges "a b". Output: size of a largest matching.
int main() {
    int left, right, m;
    std::cin >> left >> right >> m;
    std::vector<int> a(m), b(m);
    for (int i = 0; i < m; ++i) std::cin >> a[i] >> b[i];
    // [region matching]
    std::vector<int> one_left(left, 1), one_right(right, 1);
    std::vector<char> in = intersect(m, colour_rule(a, one_left), colour_rule(b, one_right));
    // [endregion]
    int size = 0;
    for (char c : in) size += c;
    std::cout << size << '\n';
}
