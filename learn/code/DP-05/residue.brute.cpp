#include <iostream>
#include <string>
int main() {
    long long n; int D, r;
    std::cin >> n >> D >> r;
    long long count = 0, total = 0;
    for (long long x = 0; x <= n; ++x) {
        long long s = 0;
        for (long long y = x; y > 0; y /= 10) s += y % 10;
        if (s % D == r) { ++count; total += x; }
    }
    std::cout << count % 1000000007 << ' ' << total % 1000000007 << '\n';
}
