#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    int q;
    long long fee;
    std::cin >> q >> fee;
    std::vector<long long> f(5001, 1);
    for (long long n = 2; n <= 5000; ++n) f[n] = std::min(n * n, fee + f[n / 2] + f[(n + 1) / 2]);
    while (q--) { int n; std::cin >> n; std::cout << f[n] << '\n'; }
}
