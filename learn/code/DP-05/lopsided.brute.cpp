#include <algorithm>
#include <iostream>
#include <string>
int main() {
    long long n;
    std::cin >> n;
    long long total = 0;
    for (long long x = 1; x <= n; ++x) {
        std::string s = std::to_string(x);
        total += std::count(s.begin(), s.end(), '0') > std::count(s.begin(), s.end(), '1');
    }
    std::cout << total << '\n';
}
