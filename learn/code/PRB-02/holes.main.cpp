#include <cstdio>
#include <iostream>
#include "holes.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::printf("%.9f\n", expected_inversions(a));
}
