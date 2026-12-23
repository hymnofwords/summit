#include <cstdint>
#include <iostream>
#include <string>

// Why "let unsigned overflow do the modulo" can be broken on purpose.
int main() {
    std::string s = "a";
    for (int round = 1; round <= 12; ++round) {
        std::string flipped = s;
        for (char& c : flipped) c = c == 'a' ? 'b' : 'a';
        std::string left = s + flipped, right = flipped + s;   // two different strings
        s += flipped;                                          // Thue-Morse grows

        std::cout << "length " << left.size();
        for (std::uint64_t base : {131ULL, 1000003ULL}) {
            std::uint64_t x = 0, y = 0;                        // arithmetic modulo 2^64
            for (char c : left) x = x * base + static_cast<std::uint64_t>(c);
            for (char c : right) y = y * base + static_cast<std::uint64_t>(c);
            std::cout << "  base " << base << (x == y ? " COLLIDE" : " differ");
        }
        std::cout << '\n';
    }
}
