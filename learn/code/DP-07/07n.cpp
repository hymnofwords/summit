#include <algorithm>
#include <iostream>
#include <unordered_map>
// counts how many sizes are stored for one very large load
std::unordered_map<long long, long long> memo;
long long f(long long n) {
    if (n == 1) return 1;
    auto it = memo.find(n);
    if (it != memo.end()) return it->second;
    long long v = std::min(n * n, 20 + f(n / 2) + f(n - n / 2));
    memo[n] = v;
    return v;
}
int main() {
    for (long long n : {1000LL, 1000000LL, 1000000000LL}) {
        memo.clear();
        long long v = f(n);
        std::cout << "n = " << n << ": cost " << v << ", stored sizes " << memo.size() << '\n';
    }
}
