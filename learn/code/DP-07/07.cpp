// A load of n parcels goes in one van for n * n, or is split into two near halves
// (each handled the same way) for an extra fee. Several loads share one fee.
#include <algorithm>
#include <iostream>
#include <unordered_map>

// [region main]
long long fee;
std::unordered_map<long long, long long> memo;         // load size -> cheapest cost

long long cheapest(long long n) {
    if (n == 1) return 1;
    auto found = memo.find(n);
    if (found != memo.end()) return found->second;     // asked before: answer at once
    long long split = fee + cheapest(n / 2) + cheapest(n - n / 2);
    long long result = std::min(n * n, split);
    memo[n] = result;                                  // store after the recursive calls
    return result;
}

int main() {
    int q;
    std::cin >> q >> fee;                              // one fee, so the memo stays valid
    while (q--) {
        long long n;
        std::cin >> n;
        std::cout << cheapest(n) << '\n';
    }
}
// [endregion]
