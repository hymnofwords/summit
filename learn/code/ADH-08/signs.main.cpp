#include <iostream>
#include "signs.hpp"
int main() {
    long long n, s;
    std::cin >> n >> s;
    std::string sign;
    if (!choose_signs(n, s, sign)) { std::cout << "NO\n"; return 0; }
    long long t = 0;
    for (long long v = 1; v <= n; ++v) t += sign[static_cast<std::size_t>(v - 1)] == '+' ? v : -v;
    std::cout << (t == s && static_cast<long long>(sign.size()) == n ? "YES" : "BROKEN") << '\n';
}
