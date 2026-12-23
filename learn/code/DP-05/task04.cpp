#include <iostream>
#include <string>
#include <vector>
// Numbers x in [0, n] with x = 0 (mod m) and digit sum = r (mod d).
int main() {
    long long n;
    int m, d, r;
    std::cin >> n >> m >> d >> r;
    std::string lim = std::to_string(n);
    std::vector<long long> memo(lim.size() * m * d, -1);
    auto go = [&](auto&& self, int pos, int value, int sum, bool tight) -> long long {
        if (pos == (int)lim.size()) return value == 0 && sum == r;
        long long* slot = tight ? nullptr : &memo[(pos * m + value) * d + sum];
        if (slot && *slot != -1) return *slot;
        int top = tight ? lim[pos] - '0' : 9;
        long long total = 0;
        for (int c = 0; c <= top; ++c)
            total += self(self, pos + 1, (value * 10 + c) % m, (sum + c) % d, tight && c == top);
        if (slot) *slot = total;
        return total;
    };
    std::cout << go(go, 0, 0, 0, true) << '\n';
}
