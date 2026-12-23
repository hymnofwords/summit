#include <algorithm>
#include <cstdio>
#include <iostream>
int main() {
    int n, lo, hi;
    std::cin >> n >> lo >> hi;
    double rings = 0;
    int people = 0;
    for (int k = lo; k <= std::min(hi, n); ++k) {
        rings += 1.0 / k;
        ++people;  // on average exactly one person sits in a ring of length k
    }
    std::printf("%.9f %d\n", rings, people);
}
