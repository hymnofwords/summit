#include <algorithm>
#include <iostream>
#include <map>
std::map<long long, long long> memo;
int calls = 0, hits = 0;
long long f(long long n) {
    ++calls;
    if (n == 1) return 1;
    if (memo.count(n)) { ++hits; return memo[n]; }
    long long v = std::min(n * n, 20 + f(n / 2) + f(n - n / 2));
    return memo[n] = v;
}
int main() {
    long long answer = f(37);
    std::cout << "| Load | In one van | Split | Stored cost |\n|---|---|---|---|\n";
    for (auto [n, v] : memo) {
        long long a = n / 2 == 1 ? 1 : memo[n / 2], b = n - n / 2 == 1 ? 1 : memo[n - n / 2];
        std::cout << "| " << n << " | " << n * n << " | " << 20 + a + b << " | " << v << " |\n";
    }
    std::cout << "\nAnswer for 37: " << answer << ". Calls: " << calls << ". Answered from the memo: " << hits << ". Stored entries: " << memo.size() << ".\n";
}
