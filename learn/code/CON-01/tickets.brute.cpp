// Different method: count each group first, then multiply.
#include <iostream>
int main() {
    int n;
    std::cin >> n;
    int children = 0, adults = 0, seniors = 0;
    for (int i = 0; i < n; i++) {
        int a;
        std::cin >> a;
        if (a >= 65) seniors++;
        else if (a >= 12) adults++;
        else children++;
    }
    std::cout << children * 5 + adults * 9 + seniors * 6 << "\n";
}
