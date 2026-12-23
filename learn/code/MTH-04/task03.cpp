#include <iostream>
#include "repeat.hpp"
int main() {
    long long n;
    int d;
    std::cin >> n >> d;
    std::cout << shortest_run(n, d) << '\n';
}
