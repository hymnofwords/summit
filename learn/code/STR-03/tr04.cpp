#include <iostream>
#include <string>
#include "str3.hpp"
int main() {
    const std::string s = "abcdecba";
    PalHash h(s, 131);
    const int l = 0, r = 8, half = (r - l) / 2;
    std::cout << "| lo | hi | mid | First mid letters | Last mid letters, read backwards | Equal? |\n|---|---|---|---|---|---|\n";
    int lo = 0, hi = half;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        bool same = h.forward(l, mid) == h.backward(r, mid);
        std::string a = s.substr(l, mid), b = s.substr(r - mid, mid);
        std::cout << "| " << lo << " | " << hi << " | " << mid << " | " << a << " | " << std::string(b.rbegin(), b.rend()) << " | " << (same ? "yes" : "no") << " |\n";
        if (same) lo = mid;
        else hi = mid - 1;
    }
    std::cout << "\nMatching outer pairs: " << lo << " of " << half << ". Inside the wrong pair: `" << s.substr(l + lo + 1, r - l - 2 * lo - 2)
              << "`, palindrome: " << (h.is_palindrome(l + lo + 1, r - lo - 1) ? "yes" : "no") << ".\n";
}
