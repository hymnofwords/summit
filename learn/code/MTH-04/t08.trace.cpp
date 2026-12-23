#include <iostream>
#include <numeric>
int main() {
    long long x = 84, y = 60, twos = 0;
    std::cout << "| Step | x | y | twos | 2^twos * gcd(x, y) | x + y |\n|---|---|---|---|---|---|\n";
    for (int step = 0;; ++step) {
        std::cout << "| " << step << " | " << x << " | " << y << " | " << twos << " | " << (std::gcd(x, y) << twos) << " | " << x + y << " |\n";
        if (x == y) break;
        if (x % 2 == 0 && y % 2 == 0) x /= 2, y /= 2, ++twos;
        else if (x % 2 == 0) x /= 2;
        else if (y % 2 == 0) y /= 2;
        else if (x > y) x = (x - y) / 2;
        else y = (y - x) / 2;
    }
}
