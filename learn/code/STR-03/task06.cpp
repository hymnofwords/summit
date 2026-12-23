#include <algorithm>
#include <iostream>
#include <string>
#include "str3.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    Trie seen;
    int kinds = 0, largest = 0;
    for (int i = 0; i < n; ++i) {
        std::string w;
        std::cin >> w;
        const std::string name = canonical(w);
        seen.add(name);
        const int count = seen.ends[seen.node(name)];
        if (count == 1) ++kinds;
        largest = std::max(largest, count);
    }
    std::cout << kinds << " " << largest << "\n";
}
