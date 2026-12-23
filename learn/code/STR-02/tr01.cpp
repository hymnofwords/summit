#include <iostream>
#include <string>

int main() {
    const int BASE = 10, MOD = 97;
    std::string s = "banana";
    long long h = 0, w = 1;
    std::cout << "| i | letter | value | prefix[i + 1] = (prefix[i] * 10 + value) mod 97 | power[i + 1] |\n|---|---|---|---|---|\n";
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        int v = s[i] - 'a' + 1;
        long long old = h;
        h = (h * BASE + v) % MOD;
        w = w * BASE % MOD;
        std::cout << "| " << i << " | " << s[i] << " | " << v << " | (" << old << " * 10 + " << v
                  << ") mod 97 = " << h << " | " << w << " |\n";
    }
}
