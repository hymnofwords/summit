#include <iostream>
#include <set>
#include "divide.hpp"
int main() {
    int n;
    std::cin >> n;
    auto a = all_divide_the_sum(n);
    if (a.empty()) { std::cout << "NO\n"; return 0; }
    long long sum = 0;
    for (auto x : a) sum += x;
    bool good = static_cast<int>(a.size()) == n && std::set<long long>(a.begin(), a.end()).size() == a.size();
    for (auto x : a) good &= x > 0 && sum % x == 0;
    std::cout << (good ? "YES" : "BROKEN") << '\n';
}
