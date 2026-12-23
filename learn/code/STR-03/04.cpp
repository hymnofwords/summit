#include <iostream>
#include <random>
#include <string>
#include "str3.hpp"

// Can s[l..r) be made a palindrome by changing at most one letter?
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    int q;
    std::cin >> s >> q;
    std::mt19937_64 rng(std::random_device{}());
    PalHash h(s, std::uniform_int_distribution<std::uint64_t>(256, MOD61 - 1)(rng));
    while (q-- > 0) {
        int l, r;
        std::cin >> l >> r;
        const int half = (r - l) / 2;
        int lo = 0, hi = half;                 // matching outer pairs: at least lo, at most hi
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (h.forward(l, mid) == h.backward(r, mid)) lo = mid;
            else hi = mid - 1;
        }
        // lo == half: already a palindrome. Otherwise pair lo is wrong: spend the change there.
        bool ok = lo == half || h.is_palindrome(l + lo + 1, r - lo - 1);
        std::cout << (ok ? "YES" : "NO") << "\n";
    }
}
