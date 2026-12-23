#include <cstdio>
#include <iostream>
#include "walk.hpp"
// Input: n, then for each room its door count and the rooms behind the doors.
int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> out(n);
    for (auto& doors : out) {
        int d;
        std::cin >> d;
        doors.resize(d);
        for (int& t : doors) std::cin >> t;
    }
    std::printf("%.9f\n", expected_steps(out));
}
