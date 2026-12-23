#include <iostream>
#include <string>
int main() {
    long long k;
    std::cin >> k;
    for (long long x = 1;; ++x) {
        std::string s = std::to_string(x);
        bool ok = true;
        for (std::size_t i = 1; i < s.size(); ++i) ok = ok && s[i] != s[i - 1];
        if (ok && --k == 0) { std::cout << x << '\n'; return 0; }
    }
}
