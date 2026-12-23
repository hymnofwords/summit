#include <iostream>
#include <map>
#include <random>
#include <string>

// With a modulus near one million, how soon do two random strings share a hash?
int main() {
    const long long MOD = 1'000'003, BASE = 911;
    std::mt19937 rng(2026);
    for (int trial = 1; trial <= 5; ++trial) {
        std::map<long long, std::string> seen;
        while (true) {
            std::string s;
            for (int i = 0; i < 8; ++i) s += static_cast<char>('a' + rng() % 26);
            long long h = 0;
            for (char c : s) h = (h * BASE + c) % MOD;
            auto [it, fresh] = seen.emplace(h, s);
            if (!fresh && it->second != s) {
                std::cout << "trial " << trial << ": " << it->second << " and " << s
                          << " share hash " << h << " after " << seen.size() << " strings\n";
                break;
            }
        }
    }
}
