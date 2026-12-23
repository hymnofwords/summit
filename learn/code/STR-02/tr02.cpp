#include <algorithm>
#include <iostream>
#include <string>
#include "hash.hpp"

int main() {
    std::string s = "banana_bandana";
    PrefixHash h(s);
    const int n = static_cast<int>(s.size()), a = 0, b = 7;
    int low = 0, high = std::min(n - a, n - b);
    std::cout << "| low | high | mid | piece from 0 | piece from 7 | equal hashes? |\n|---|---|---|---|---|---|\n";
    while (low < high) {
        int mid = low + (high - low + 1) / 2;
        bool same = h.get(a, mid) == h.get(b, mid);
        std::cout << "| " << low << " | " << high << " | " << mid << " | " << s.substr(a, mid) << " | "
                  << s.substr(b, mid) << " | " << (same ? "yes, low = mid" : "no, high = mid - 1") << " |\n";
        if (same) low = mid;
        else high = mid - 1;
    }
    std::cout << "| " << low << " | " << high << " | stop | common prefix " << s.substr(a, low) << " | | |\n";
}
