#include <iostream>
#include "spread.hpp"
int main() {
    std::cout << "| n | Ordering |\n|---|---|\n";
    for (int n = 1; n <= 8; ++n) {
        std::cout << "| " << n << " | `";
        bool first = true;
        for (auto v : spread(n)) std::cout << (first ? "" : " ") << v, first = false;
        std::cout << "` |\n";
    }
}
