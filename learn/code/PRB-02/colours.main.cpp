#include <cstdio>
#include <iostream>
#include "colours.hpp"
// Input: m k, then m colour counts. Output: the expected number of colours seen.
int main() {
    int m, k;
    std::cin >> m >> k;
    std::vector<int> count(m);
    for (int& c : count) std::cin >> c;
    std::printf("%.9f\n", expected_colours(count, k));
}
