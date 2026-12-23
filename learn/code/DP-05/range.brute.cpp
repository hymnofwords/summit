#include <algorithm>
#include <iostream>
#include <string>
int main() {
    long long a, b; int k;
    std::cin >> a >> b >> k;
    long long total = 0;
    for (long long x = a; x <= b; ++x) {
        std::string s = std::to_string(x);
        total += std::count(s.begin(), s.end(), '7') == k;
    }
    std::cout << total << '\n';
}
