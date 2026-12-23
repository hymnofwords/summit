#include <algorithm>
#include <iostream>
#include <unordered_map>
long long fee;
std::unordered_map<long long, long long> memo;
long long f(long long n) {
    if (n <= 1) return n;
    auto it = memo.find(n);
    if (it != memo.end()) return it->second;
    long long v = std::min(n * n, fee + f(n / 3) + f((n + 1) / 3) + f((n + 2) / 3));
    memo[n] = v;
    return v;
}
int main() {
    int q;
    std::cin >> q >> fee;
    while (q--) { long long n; std::cin >> n; std::cout << f(n) << '\n'; }
}
