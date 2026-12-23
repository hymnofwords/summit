#include <iostream>
#include "bell.hpp"
// Input: n index. Output: B(n), then the labels of that grouping.
int main() {
    int n;
    long long index;
    std::cin >> n >> index;
    long long total = bell_numbers(n)[n];
    std::cout << total << '\n';
    for (int g : grouping(n, index % total)) std::cout << g << ' ';
    std::cout << '\n';
}
