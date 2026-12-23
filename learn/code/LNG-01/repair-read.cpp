#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> bottle(n);
    for (int i = 0; i < n; i++) std::cin >> bottle[i];

    int total = 0;
    int empty = 0;
    for (int i = 0; i <= n; i++) {
        total += bottle[i];
        if (bottle[i] == 0) empty++;
    }
    std::cout << total << ' ' << empty << "\n";
}
