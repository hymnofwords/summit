#include <algorithm>
#include <iostream>
#include "strings.hpp"

int main() {
    std::string a, b;
    std::cin >> a >> b;
    // The last prefix-function value of b#a is the longest end of a that begins b.
    int overlap = prefix_function(b + '#' + a).back();
    std::cout << a + b.substr(overlap) << '\n';
}
