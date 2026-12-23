// Toggle slots; find the first open slot >= s whose number leaves remainder r mod k.
#include <bit>
#include <cstdint>
#include <iostream>
#include <vector>
using Word = std::uint64_t;
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    int words = (n + 63) / 64;
    std::vector<Word> open(words, 0);
    std::vector<std::vector<Word>> every(64);
    for (int k = 1; k < 64; ++k) {
        every[k].assign(words, 0);
        for (int x = 0; x < n; x += k) every[k][x / 64] |= Word{1} << (x % 64);
    }
    while (q--) {
        int type;
        std::cin >> type;
        if (type == 1) {
            int x;
            std::cin >> x;
            open[x / 64] ^= Word{1} << (x % 64);
            continue;
        }
        int k, r, s, found = -1;
        std::cin >> k >> r >> s;
        if (k < 64) {
            for (int w = s / 64; w < words && found < 0; ++w) {
                Word mask = every[k][w] << r;
                if (r && w) mask |= every[k][w - 1] >> (64 - r);
                Word hit = open[w] & mask;
                if (w == s / 64) hit &= ~Word{0} << (s % 64);
                if (hit) found = w * 64 + std::countr_zero(hit);
            }
        } else {
            int x = s <= r ? r : r + (s - r + k - 1) / k * k;
            for (; x < n && found < 0; x += k)
                if (open[x / 64] >> (x % 64) & 1) found = x;
        }
        std::cout << found << '\n';
    }
}
