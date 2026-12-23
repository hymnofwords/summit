#include <iostream>
#include "str3.hpp"

int main() {
    int n, limit;
    std::cin >> n >> limit;
    XorTrie t;
    long long pairs = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        pairs += t.count_below(x, limit);   // partners that came earlier
        t.add(x);
    }
    std::cout << pairs << "\n";
}
