#include <algorithm>
#include <iostream>
#include <string>
int main() {
    long long n; int k;
    std::cin >> n >> k;
    long long total = 0;
    for (long long x = 0; x <= n; ++x) {
        std::string s = std::to_string(x);
        total += std::count(s.begin(), s.end(), '7') == k;
    }
    std::cout << total << '\n';
}
