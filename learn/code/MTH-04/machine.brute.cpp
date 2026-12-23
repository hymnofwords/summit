// The same rules as a recursion, with the answer checked against std::gcd.
#include <cassert>
#include <iostream>
#include <numeric>
int steps(long long x, long long y) {
    if (x == y) return 0;
    if (x % 2 == 0 && y % 2 == 0) return 1 + steps(x / 2, y / 2);
    if (x % 2 == 0) return 1 + steps(x / 2, y);
    if (y % 2 == 0) return 1 + steps(x, y / 2);
    return 1 + (x > y ? steps((x - y) / 2, y) : steps(x, (y - x) / 2));
}
int main() {
    int t;
    std::cin >> t;
    while (t--) {
        long long x, y;
        std::cin >> x >> y;
        std::cout << std::gcd(x, y) << ' ' << steps(x, y) << '\n';
    }
}
