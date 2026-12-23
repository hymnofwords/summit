#include <iostream>
#include <string>
#include "str3.hpp"
// count the splits of a text into distinct stored words
int main() {
    int n;
    std::cin >> n;
    Trie t;
    for (int i = 0; i < n; ++i) {
        std::string w;
        std::cin >> w;
        t.add(w);
    }
    std::string text;
    std::cin >> text;
    std::cout << count_splits(t, text) << "\n";
}
