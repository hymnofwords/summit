#include <bitset>
#include <iostream>
#include "str3.hpp"
int main() {
    XorTrie t;
    for (int y : {3, 10, 5, 12}) t.add(y);
    const int x = 6;
    std::cout << "| Bit | Bit of 6 | Bit we want | Does that branch exist? | Bit we take | Answer so far |\n|---|---|---|---|---|---|\n";
    int v = 0, result = 0;
    for (int b = XorTrie::BITS - 1; b >= 0; --b) {
        int xb = x >> b & 1, want = xb ^ 1;
        bool has = t.alive(t.go[v][want]);
        int take = has ? want : xb;
        if (has) result |= 1 << b;
        v = t.go[v][take];
        if (b <= 3)
            std::cout << "| " << b << " | " << xb << " | " << want << " | " << (has ? "yes" : "no") << " | " << take << " | " << std::bitset<4>(result) << " (" << result << ") |\n";
    }
    std::cout << "\n| Stored y | y in bits | 6 XOR y |\n|---|---|---|\n";
    for (int y : {3, 10, 5, 12}) std::cout << "| " << y << " | " << std::bitset<4>(y) << " | " << (x ^ y) << " |\n";
}
