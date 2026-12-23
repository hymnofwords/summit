#include <iostream>
#include "mono.hpp"
int main() {
    std::vector<int> a{5, 8, 2, 9, 4, 1, 7};
    auto p = labels(a);
    std::cout << "| Position | Value | Rising ending here | Falling ending here |\n|---|---|---|---|\n";
    for (std::size_t i = 0; i < a.size(); ++i)
        std::cout << "| " << i << " | " << a[i] << " | " << p[i].first << " | " << p[i].second << " |\n";
}
