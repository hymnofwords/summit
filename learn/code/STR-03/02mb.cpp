#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    int best = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i, x = 0; j < n; ++j) best = std::max(best, x ^= a[j]);
    std::cout << best << "\n";
}
