#include <iostream>
#include "strings.hpp"

int main() {
    std::string p, keys;
    std::cin >> p >> keys;
    std::vector<int> pi = prefix_function(p);
    const int m = static_cast<int>(p.size());
    // One entry per letter on screen: matched state and occurrences so far.
    std::vector<int> state{0}, total{0};
    for (std::size_t i = 0; i < keys.size(); ++i) {
        char c = keys[i];
        if (c == '<') {
            if (state.size() > 1) {
                state.pop_back();
                total.pop_back();
            }
        } else {
            int k = state.back();
            if (k == m) k = pi[k - 1];
            while (k > 0 && p[k] != c) k = pi[k - 1];
            if (p[k] == c) ++k;
            state.push_back(k);
            total.push_back(total.back() + (k == m ? 1 : 0));
        }
        std::cout << (i ? " " : "") << total.back();
    }
    std::cout << '\n';
}
