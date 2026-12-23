#include <iostream>
#include <string>
#include <vector>
#include "str3.hpp"

int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> words(n);
    Trie t;
    for (std::string& w : words) {
        std::cin >> w;
        t.add(w);
    }
    for (const std::string& w : words) {
        const int len = static_cast<int>(w.size());
        int presses = len, v = 0;
        for (int k = 1; k + 1 < len; ++k) {       // k letters and then Enter must beat len
            v = t.go[v][w[k - 1] - 'a'];
            if (t.pass[v] == 1) {                 // only this word starts this way
                presses = k + 1;
                break;
            }
        }
        std::cout << presses << "\n";
    }
}
