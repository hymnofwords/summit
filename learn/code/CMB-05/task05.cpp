#include <iostream>
#include "cycles.hpp"
int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> allowed(n + 1, 0);
    for (int i = 0; i < k; ++i) {
        int len;
        std::cin >> len;
        if (len <= n) allowed[len] = 1;
    }
    std::cout << allowed_functions(n, allowed) << '\n';
}
