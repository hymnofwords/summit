#include <algorithm>
#include <iostream>
#include <string>
#include "hash.hpp"

int main() {
    std::string s = "stationstable";
    PrefixHash h(s);
    const int n = static_cast<int>(s.size());
    int first = 0, second = 7;                    // "station..." and "stable"

    int low = 0, high = std::min(n - first, n - second);
    while (low < high) {
        int mid = low + (high - low + 1) / 2;     // is a common prefix of length mid possible?
        bool same = h.get(first, mid) == h.get(second, mid);
        std::cout << "low " << low << " high " << high << " try " << mid
                  << (same ? " same\n" : " different\n");
        if (same) low = mid;
        else high = mid - 1;
    }
    std::cout << "common prefix " << low << '\n';
    std::cout << "next letters " << s[first + low] << ' ' << s[second + low] << '\n';
}
