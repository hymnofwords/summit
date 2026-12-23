#include <cstdio>
#include <iostream>
#include "peak.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<int> faces(n);
    for (int& f : faces) std::cin >> f;
    std::printf("%.9f %.9f\n", expected_peak(faces), expected_low(faces));
}
