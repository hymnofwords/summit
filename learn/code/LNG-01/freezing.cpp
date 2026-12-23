#include <iostream>

int main() {
    int n;
    std::cin >> n;
    int freezing = 0;                 // days with a reading of exactly 0
    for (int i = 0; i < n; i++) {
        int t;
        std::cin >> t;
        if (t = 0) freezing++;        // meant: t == 0
    }
    std::cout << freezing << "\n";
}
